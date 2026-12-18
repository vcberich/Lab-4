#include "chatserver.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QMetaObject>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
}

ChatServer::~ChatServer()
{
    stopServer();
}

QStringList ChatServer::userNames() const
{
    QStringList names;
    for (auto it = m_userNames.constBegin(); it != m_userNames.constEnd(); ++it)
        names << it.value();
    names.sort();
    return names;
}

ServerWorker *ChatServer::findWorker(const QString &userName) const
{
    for (auto it = m_userNames.constBegin(); it != m_userNames.constEnd(); ++it) {
        if (it.value() == userName)
            return it.key();
    }
    return nullptr;
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    // 每个客户端开一个工作线程：socket 的收发都在那个线程里完成，
    // 服务器线程只负责“接收连接”和“消息分发”
    QThread *thread = new QThread(this);
    ServerWorker *worker = new ServerWorker();      // 不带 parent，下一步要 moveToThread

    worker->moveToThread(thread);
    m_threads.append(thread);
    m_clients.append(worker);

    // 工作线程里的信号连回服务器线程，跨线程会自动变成队列连接
    connect(worker, &ServerWorker::logMessage, this, &ChatServer::logMessage);
    connect(worker, &ServerWorker::jsonReceived, this, &ChatServer::onJsonReceived);
    connect(worker, &ServerWorker::disconnected, this, &ChatServer::onWorkerDisconnected);
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);

    thread->start();

    // 注意：socket 必须在它所属的线程里接管，所以这里是“投递”过去执行
    QMetaObject::invokeMethod(worker, [worker, socketDescriptor]() {
        worker->setSocketDescriptor(socketDescriptor);
    }, Qt::QueuedConnection);

    emit logMessage(QStringLiteral("新的连接接入（当前连接数 %1）").arg(m_clients.size()));
}

void ChatServer::onJsonReceived(const QJsonObject &json)
{
    // 这个槽是工作线程跨线程投递过来的，执行在服务器线程里，
    // 所以对 m_clients / m_userNames 的修改都在同一个线程，不会有竞争
    ServerWorker *worker = qobject_cast<ServerWorker *>(sender());
    if (!worker)
        return;

    const QString type = json.value(QStringLiteral("type")).toString();

    // ---------------- 登录 ----------------
    if (type == QLatin1String("login")) {
        const QString name = json.value(QStringLiteral("user")).toString().trimmed();

        if (name.isEmpty()) {
            sendJsonTo(worker, makeMessage(QStringLiteral("昵称不能为空"), QStringLiteral("error")));
            return;
        }
        if (findWorker(name)) {
            sendJsonTo(worker, makeMessage(QStringLiteral("昵称“%1”已被占用，请换一个").arg(name),
                                           QStringLiteral("error")));
            return;
        }

        m_userNames.insert(worker, name);
        emit logMessage(QStringLiteral("用户 %1 加入聊天室").arg(name));

        QJsonObject ok;
        ok[QStringLiteral("type")] = QStringLiteral("loginok");
        ok[QStringLiteral("user")] = name;
        sendJsonTo(worker, ok);

        broadcastUserList();
        broadcastJson(makeMessage(QStringLiteral("%1 加入了聊天室").arg(name)), worker);
        return;
    }

    const QString name = m_userNames.value(worker);   // 没登录的话下面是空字符串

    // ---------------- 广播消息 ----------------
    if (type == QLatin1String("message")) {
        if (name.isEmpty())
            return;                                   // 没登录不能发言
        const QString text = json.value(QStringLiteral("text")).toString();
        if (text.isEmpty())
            return;

        QJsonObject out;
        out[QStringLiteral("type")] = QStringLiteral("message");
        out[QStringLiteral("from")] = name;
        out[QStringLiteral("text")] = text;
        broadcastJson(out);                           // 含自己，客户端统一显示

        emit logMessage(QStringLiteral("[广播] %1：%2").arg(name, text));
        return;
    }

    // ---------------- 私聊（选做）----------------
    if (type == QLatin1String("private")) {
        const QString to = json.value(QStringLiteral("to")).toString();
        const QString text = json.value(QStringLiteral("text")).toString();
        if (name.isEmpty() || to.isEmpty() || text.isEmpty())
            return;

        ServerWorker *target = findWorker(to);
        if (!target) {
            sendJsonTo(worker, makeMessage(QStringLiteral("用户 %1 不在线").arg(to),
                                           QStringLiteral("error")));
            return;
        }

        QJsonObject out;
        out[QStringLiteral("type")] = QStringLiteral("private");
        out[QStringLiteral("from")] = name;
        out[QStringLiteral("to")] = to;
        out[QStringLiteral("text")] = text;

        sendJsonTo(target, out);                      // 发给对方
        if (target != worker)
            sendJsonTo(worker, out);                  // 发送者自己也显示一份

        emit logMessage(QStringLiteral("[私聊] %1 → %2：%3").arg(name, to, text));
        return;
    }

    // ---------------- 主动退出 ----------------
    if (type == QLatin1String("logout")) {
        QMetaObject::invokeMethod(worker, [worker]() {
            worker->disconnectClient();
        }, Qt::QueuedConnection);
        return;
    }
}

void ChatServer::onWorkerDisconnected()
{
    ServerWorker *worker = qobject_cast<ServerWorker *>(sender());
    if (!worker)
        return;

    if (!m_clients.removeOne(worker))
        return;                                       // stopServer 已经清理过了

    const QString name = m_userNames.take(worker);

    // 结束这个连接对应的工作线程
    if (QThread *thread = worker->thread()) {
        m_threads.removeOne(thread);
        thread->quit();
        thread->wait(1000);
        thread->deleteLater();
    }

    if (name.isEmpty()) {
        emit logMessage(QStringLiteral("一个尚未登录的连接断开了"));
        return;
    }

    emit logMessage(QStringLiteral("用户 %1 离开聊天室").arg(name));
    broadcastUserList();
    broadcastJson(makeMessage(QStringLiteral("%1 离开了聊天室").arg(name)));
}

void ChatServer::sendJsonTo(ServerWorker *worker, const QJsonObject &json)
{
    if (!worker)
        return;
    // worker 在别的线程里，直接调它的槽是不安全的，用队列方式投递过去
    QMetaObject::invokeMethod(worker, [worker, json]() {
        worker->sendJson(json);
    }, Qt::QueuedConnection);
}

void ChatServer::sendJsonTo(const QString &userName, const QJsonObject &json)
{
    sendJsonTo(findWorker(userName), json);
}

void ChatServer::broadcastJson(const QJsonObject &json, ServerWorker *exclude)
{
    for (ServerWorker *worker : m_clients) {
        if (worker == exclude)
            continue;
        sendJsonTo(worker, json);
    }
}

void ChatServer::broadcastUserList()
{
    const QStringList names = userNames();

    QJsonArray array;
    for (const QString &name : names)
        array.append(name);

    QJsonObject json;
    json[QStringLiteral("type")] = QStringLiteral("userlist");
    json[QStringLiteral("users")] = array;
    broadcastJson(json);

    emit logMessage(QStringLiteral("当前在线（%1）：%2")
                        .arg(names.size())
                        .arg(names.join(QStringLiteral(", "))));
}

QJsonObject ChatServer::makeMessage(const QString &text, const QString &type) const
{
    QJsonObject json;
    json[QStringLiteral("type")] = type;
    json[QStringLiteral("text")] = text;
    return json;
}

void ChatServer::stopServer()
{
    if (!isListening() && m_clients.isEmpty())
        return;

    close();                                          // 不再接收新连接

    // 断开所有客户端（同样是跨线程投递）
    const QList<ServerWorker *> clients = m_clients;
    m_clients.clear();
    m_userNames.clear();
    for (ServerWorker *worker : clients) {
        QMetaObject::invokeMethod(worker, [worker]() {
            worker->disconnectClient();
        }, Qt::QueuedConnection);
    }

    // 结束所有工作线程
    const QList<QThread *> threads = m_threads;
    m_threads.clear();
    for (QThread *thread : threads) {
        thread->quit();
        thread->wait(1000);
        thread->deleteLater();
    }

    emit logMessage(QStringLiteral("服务器已停止，所有客户端已断开"));
}
