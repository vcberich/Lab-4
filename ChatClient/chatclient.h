#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QJsonObject>
#include <QTcpSocket>

// 客户端网络层：只负责“连接 / 收发 JSON”，不关心界面。
// 收到数据后解析成 QJsonObject 用信号抛给 MainWindow 处理。
class ChatClient : public QObject
{
    Q_OBJECT

public:
    static constexpr quint16 kDefaultPort = 1967;   // 服务器端口，与服务器端保持一致

    explicit ChatClient(QObject *parent = nullptr);

    bool isConnected() const;
    QString userName() const { return m_userName; }

public slots:
    void connectToServer(const QString &address, quint16 port = kDefaultPort);
    void disconnectFromServer();
    void login(const QString &userName);                                   // 发登录消息
    void sendMessage(const QString &text);                                 // 广播消息
    void sendPrivateMessage(const QString &to, const QString &text);       // 私聊（选做）
    void logout();                                                         // 主动退出
    void sendJson(const QJsonObject &json);

signals:
    void connected();
    void disconnected();
    void errorOccurred(const QString &message);
    void jsonReceived(const QJsonObject &json);

private slots:
    void onReadyRead();
    void onSocketDisconnected();
    void onSocketError(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket *m_clientSocket = nullptr;
    QString m_userName;
};

#endif // CHATCLIENT_H
