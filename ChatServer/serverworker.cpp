#include "serverworker.h"

#include <QDataStream>
#include <QJsonDocument>

namespace {
// 收发两端用同一个数据流版本，保证序列化格式一致
const int kStreamVersion = QDataStream::Qt_5_12;
}

ServerWorker::ServerWorker(QObject *parent)
    : QObject(parent)
{
    m_serverSocket = new QTcpSocket(this);

    connect(m_serverSocket, &QTcpSocket::readyRead, this, &ServerWorker::onReadyRead);
    connect(m_serverSocket, &QTcpSocket::disconnected, this, &ServerWorker::onSocketDisconnected);
}

ServerWorker::~ServerWorker()
{
}

bool ServerWorker::setSocketDescriptor(qintptr socketDescriptor)
{
    const bool ok = m_serverSocket->setSocketDescriptor(socketDescriptor);
    if (!ok)
        emit logMessage(QStringLiteral("接管新连接失败"));
    return ok;
}

void ServerWorker::onReadyRead()
{
    // 用事务读：一条消息没收完整就回滚，等下一次 readyRead 再补，
    // 这样粘包、拆包都不会解析错
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(kStreamVersion);

    for (;;) {
        socketStream.startTransaction();

        QByteArray jsonData;
        socketStream >> jsonData;

        if (!socketStream.commitTransaction())
            break;                       // 数据还没到齐

        QJsonParseError parseError{};
        const QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
        if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
            emit logMessage(QStringLiteral("收到无法解析的数据：%1").arg(QString::fromUtf8(jsonData)));
            continue;
        }

        emit jsonReceived(doc.object());   // 解析完交给 ChatServer 统一处理
    }
}

void ServerWorker::onSocketDisconnected()
{
    emit disconnected();
}

void ServerWorker::sendJson(const QJsonObject &json)
{
    if (m_serverSocket->state() != QAbstractSocket::ConnectedState)
        return;

    QDataStream serverStream(m_serverSocket);
    serverStream.setVersion(kStreamVersion);
    serverStream << QJsonDocument(json).toJson(QJsonDocument::Compact);
}

void ServerWorker::disconnectClient()
{
    if (m_serverSocket->state() != QAbstractSocket::UnconnectedState)
        m_serverSocket->disconnectFromHost();
}
