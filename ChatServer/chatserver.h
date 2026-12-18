#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QStringList>
#include <QThread>

#include "serverworker.h"

// 聊天服务器：
//  - incomingConnection() 为每个客户端 new 一个 ServerWorker，并 moveToThread 到独立线程；
//  - 所有业务逻辑（登录、广播、私聊、用户列表）都在服务器线程里集中处理，
//    靠“跨线程队列连接”跟各工作线程通信，因此不需要加锁；
//  - 客户端断开会自动从列表里移除并广播新的用户列表。
class ChatServer : public QTcpServer
{
    Q_OBJECT

public:
    static constexpr quint16 kDefaultPort = 1967;   // 服务器监听端口

    explicit ChatServer(QObject *parent = nullptr);
    ~ChatServer() override;

    int clientCount() const { return m_clients.size(); }
    QStringList userNames() const;

protected:
    void incomingConnection(qintptr socketDescriptor) override;

signals:
    void logMessage(const QString &msg);

public slots:
    void stopServer();

private slots:
    void onJsonReceived(const QJsonObject &json);   // 来自某个客户端的一条 JSON
    void onWorkerDisconnected();                    // 某个客户端断开

private:
    ServerWorker *findWorker(const QString &userName) const;

    // 跨线程发给某个客户端（队列连接，不要直接调用对方的槽）
    void sendJsonTo(ServerWorker *worker, const QJsonObject &json);
    void sendJsonTo(const QString &userName, const QJsonObject &json);
    void broadcastJson(const QJsonObject &json, ServerWorker *exclude = nullptr);
    void broadcastUserList();
    QJsonObject makeMessage(const QString &text, const QString &type = QStringLiteral("system")) const;

    QList<ServerWorker *> m_clients;               // 所有连接（含还没登录的）
    QList<QThread *> m_threads;                    // 每个连接对应的工作线程
    QHash<ServerWorker *, QString> m_userNames;    // 已登录的连接 -> 昵称
};

#endif // CHATSERVER_H
