#include "chatclient.h"

#include <QDataStream>
#include <QJsonDocument>

namespace {
// 收发两端用同一个数据流版本
const int kStreamVersion = QDataStream::Qt_5_12;
}

ChatClient::ChatClient(QObject *parent)
    : QObject(parent)
{
    m_clientSocket = new QTcpSocket(this);

    connect(m_clientSocket, &QTcpSocket::connected, this, &ChatClient::connected);
    connect(m_clientSocket, &QTcpSocket::disconnected, this, &ChatClient::onSocketDisconnected);
    connect(m_clientSocket, &QTcpSocket::readyRead, this, &ChatClient::onReadyRead);
    connect(m_clientSocket, &QAbstractSocket::errorOccurred, this, &ChatClient::onSocketError);
}

bool ChatClient::isConnected() const
{
    return m_clientSocket->state() == QAbstractSocket::ConnectedState;
}

void ChatClient::connectToServer(const QString &address, quint16 port)
{
    m_clientSocket->abort();          // 先清掉上一次的连接，避免残留状态
    m_clientSocket->connectToHost(address, port);
}

void ChatClient::disconnectFromServer()
{
    if (m_clientSocket->state() != QAbstractSocket::UnconnectedState)
        m_clientSocket->disconnectFromHost();
}

void ChatClient::login(const QString &userName)
{
    m_userName = userName;

    QJsonObject json;
    json[QStringLiteral("type")] = QStringLiteral("login");
    json[QStringLiteral("user")] = userName;
    sendJson(json);
}

void ChatClient::sendMessage(const QString &text)
{
    if (text.isEmpty())
        return;

    QJsonObject json;
    json[QStringLiteral("type")] = QStringLiteral("message");
    json[QStringLiteral("text")] = text;
    sendJson(json);
}

void ChatClient::sendPrivateMessage(const QString &to, const QString &text)
{
    if (to.isEmpty() || text.isEmpty())
        return;

    QJsonObject json;
    json[QStringLiteral("type")] = QStringLiteral("private");
    json[QStringLiteral("to")] = to;
    json[QStringLiteral("text")] = text;
    sendJson(json);
}

void ChatClient::logout()
{
    QJsonObject json;
    json[QStringLiteral("type")] = QStringLiteral("logout");
    sendJson(json);
}

void ChatClient::sendJson(const QJsonObject &json)
{
    if (!isConnected())
        return;

    QDataStream stream(m_clientSocket);
    stream.setVersion(kStreamVersion);
    stream << QJsonDocument(json).toJson(QJsonDocument::Compact);
}

void ChatClient::onReadyRead()
{
    // 和服务器一样用事务读，保证一条消息收完整才解析
    QDataStream socketStream(m_clientSocket);
    socketStream.setVersion(kStreamVersion);

    for (;;) {
        socketStream.startTransaction();

        QByteArray jsonData;
        socketStream >> jsonData;

        if (!socketStream.commitTransaction())
            break;

        QJsonParseError parseError{};
        const QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
        if (parseError.error != QJsonParseError::NoError || !doc.isObject())
            continue;

        emit jsonReceived(doc.object());
    }
}

void ChatClient::onSocketDisconnected()
{
    emit disconnected();
}

void ChatClient::onSocketError(QAbstractSocket::SocketError)
{
    emit errorOccurred(m_clientSocket->errorString());
}
