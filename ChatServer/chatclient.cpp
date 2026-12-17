#include "chatclient.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>
ChatClient::ChatClient(QObject *parent)
    : QObject{parent}
{}

void ChatClient::onReadyRead()
{

}

void ChatClient::sendMessage(const QString &text, const QString &type)
{

}

void ChatClient::connectToServer(const QHostAddress &address, quint16 port)
{
    if(m_clientSocket->state()!=QAbstractSocket::ConnectedState)
        return;


    if(!text.isEmpty()){
        QDataStream serverStreanm(m_clientSocket);
        serverStreanm.setVersion(QDataStream::Qt_5_12);


        QJsonObject message;
        message["type"]=type;
        message["text"]=text;

        serverStream << QJsonDocument(message).toJson();
    }
}
