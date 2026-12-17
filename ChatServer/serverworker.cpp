#include "serverworker.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{

    m_serverSocket = new QTcpSocket(this);
    connect(m_serverSocket,&QTcpSocket::readyRead,this,&ServerWorker::onReadyRead);
}

bool ServerWorker::setSocketDescriptor(qintptr socktDescriptor){
    return m_serverSocket->setSocketDescriptor(socktDescriptor);
}

void ServerWorker::onReadyRead(){
    QByteArray jsonData;
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::QT_5_12);
    for(;;){
        socketStream.startTransaction();
        socketStream>>jsonData;
        if(socketStream.commitTransaction()){
            emit logMessage(QString::fromUtf8(jsonData));
            sendMessage("I recieved message");

        }else{
            break;
        }
    }
}

void ServerWorker::sendMessage(const QString &text,const QStirng&type)
{
    if(m_serverSocket->state()!=QAbstractSocket::ConnectedState)
        return;

    if(!text.isEmpty()){
        QDataStream serverStreanm(m_serverSocket);
        serverStreanm.setVersion(QDataStream::Qt_5_12);


        QJsonObject message;
        message["type"]=type;
        message["text"]=text;

        serverStream << QJsonDocument(message).toJson();
    }
}










