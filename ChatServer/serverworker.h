#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QJsonObject>
#include <QTcpSocket>

// 一个 ServerWorker 负责一个客户端连接。
// 它会被 moveToThread 到独立的工作线程里，因此它的槽函数都在那个线程中执行；
// 与 ChatServer 之间只通过信号槽通信（跨线程时自动变成队列连接），
// 不会在别的线程里直接操作这个 socket。
class ServerWorker : public QObject
{
    Q_OBJECT

public:
    explicit ServerWorker(QObject *parent = nullptr);
    ~ServerWorker();

public slots:
    bool setSocketDescriptor(qintptr socketDescriptor);   // 接管这个连接（在所属线程里调用）
    void onReadyRead();                                   // 收到数据 -> 拆出完整的 JSON
    void onSocketDisconnected();                          // 对端断开
    void sendJson(const QJsonObject &json);               // 发一条 JSON 给客户端
    void disconnectClient();                              // 主动断开这个连接

signals:
    void logMessage(const QString &msg);
    void jsonReceived(const QJsonObject &json);
    void disconnected();

private:
    QTcpSocket *m_serverSocket = nullptr;
};

#endif // SERVERWORKER_H
