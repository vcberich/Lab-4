#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    m_chatClient = new ChatClient(this);
    connect(m_chatClient,&ChatClient::connected,this,&MainWindow::connectedToServer);
    connect(m_chatClient,&ChatClient::messageReceived,this,&MainWindow::messageReceived);

}



MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_login_bt_clicked()
{
    m_chatClient->connectToServer(QHostAddress(ui->serverEdit->text()),1967);
}


void MainWindow::on_save_bt_clicked()
{

}


void MainWindow::on_logout_bt_clicked()
{
        ui->stackedWidget->setCurrentWidget(ui->loginPage);
}

void MainWindow::connectedToServer()
{
    ui->stackedWidget->setCurrentWidget(ui->chatPage);

}

void MainWindow::messageReceived(const QString &text)
{

}

