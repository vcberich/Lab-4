#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_chatServer = new ChatServer(this);

    connect(m_chatServer,&ChatServer::logMessage,this,&MainWindow::logMessage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_StartStop_bt_clicked()
{
    if(m_chatServer->isListening()){
        m_chatServer->StopServer();
        ui->StartStop_bt->setText("启动服务器");
        logMessage("服务器已停止");

    }else{
    if(!m_chatServer->listen(QHostAddress::Any,1976)){
        QMessageBox::critical(this,"错误","无法启动服务器");
        return;

    }
    logMessage("服务器已启动");
    ui->StartStop_bt->setText("停止服务器");
    }

}

void MainWindow::logMessage(const QString &msg)
{
    ui->plainTextEdit->appendPlainText(msg);
}

