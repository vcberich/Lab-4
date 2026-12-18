#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_chatServer = new ChatServer(this);
    connect(m_chatServer, &ChatServer::logMessage, this, &MainWindow::logMessage);

    setWindowTitle(QStringLiteral("聊天服务器（端口 %1）").arg(ChatServer::kDefaultPort));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_StartStop_bt_clicked()
{
    if (m_chatServer->isListening()) {
        // 停止服务器：断开所有客户端、结束工作线程
        m_chatServer->stopServer();
        ui->StartStop_bt->setText(QStringLiteral("启动服务器"));
    } else {
        if (!m_chatServer->listen(QHostAddress::Any, ChatServer::kDefaultPort)) {
            QMessageBox::critical(this, QStringLiteral("错误"),
                                  QStringLiteral("无法启动服务器：%1").arg(m_chatServer->errorString()));
            logMessage(QStringLiteral("启动失败：%1").arg(m_chatServer->errorString()));
            return;
        }
        logMessage(QStringLiteral("服务器已启动，监听端口 %1").arg(ChatServer::kDefaultPort));
        ui->StartStop_bt->setText(QStringLiteral("停止服务器"));
    }
}

void MainWindow::logMessage(const QString &msg)
{
    ui->plainTextEdit->appendPlainText(
        QStringLiteral("[%1] %2").arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss")), msg));
}
