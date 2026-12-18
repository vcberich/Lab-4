#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QInputDialog>
#include <QJsonArray>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    setWindowTitle(QStringLiteral("谭志桉的聊天室"));

    m_chatClient = new ChatClient(this);
    connect(m_chatClient, &ChatClient::connected, this, &MainWindow::connectedToServer);
    connect(m_chatClient, &ChatClient::disconnected, this, &MainWindow::disconnectedFromServer);
    connect(m_chatClient, &ChatClient::jsonReceived, this, &MainWindow::messageReceived);
    connect(m_chatClient, &ChatClient::errorOccurred, this, &MainWindow::onSocketError);

    // 在输入框里按回车也能发送
    connect(ui->savelineEdit, &QLineEdit::returnPressed, this, &MainWindow::on_save_bt_clicked);

    // 用户列表右键菜单 -> 发私聊
    ui->userlistWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->userlistWidget, &QWidget::customContextMenuRequested,
            this, &MainWindow::onUserListMenu);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resetLoginButton()
{
    ui->login_bt->setEnabled(true);
    ui->login_bt->setText(QStringLiteral("登录聊天室"));
}

void MainWindow::appendLine(const QString &text)
{
    ui->romtextEdit->append(QStringLiteral("[%1] %2")
                                .arg(QTime::currentTime().toString(QStringLiteral("HH:mm:ss")), text));
}

// ---------------- 登录 ----------------
void MainWindow::on_login_bt_clicked()
{
    const QString name = ui->UsernameEdit->text().trimmed();
    const QString host = ui->serverEdit->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先填写昵称"));
        return;
    }
    if (host.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("请先填写服务器地址"));
        return;
    }

    m_pendingName = name;
    ui->login_bt->setEnabled(false);
    ui->login_bt->setText(QStringLiteral("连接中…"));

    m_chatClient->connectToServer(host, ChatClient::kDefaultPort);
}

void MainWindow::connectedToServer()
{
    // TCP 连上之后再发登录消息，等服务器确认（loginok）才进聊天页
    resetLoginButton();
    m_chatClient->login(m_pendingName);
}

void MainWindow::disconnectedFromServer()
{
    resetLoginButton();

    if (ui->stackedWidget->currentWidget() == ui->chatPage) {
        QMessageBox::information(this, QStringLiteral("提示"),
                                 QStringLiteral("与服务器的连接已断开"));
    }

    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->userlistWidget->clear();
    ui->romtextEdit->clear();
}

void MainWindow::onSocketError(const QString &message)
{
    // 只有在登录页时（连不上服务器）才提示；聊天中服务器关掉由 disconnectedFromServer 处理
    if (ui->stackedWidget->currentWidget() != ui->loginPage)
        return;

    resetLoginButton();
    QMessageBox::warning(this, QStringLiteral("连接失败"),
                         QStringLiteral("无法连接到服务器：\n%1").arg(message));
}

// ---------------- 服务器发来的 JSON ----------------
void MainWindow::messageReceived(const QJsonObject &json)
{
    const QString type = json.value(QStringLiteral("type")).toString();

    if (type == QLatin1String("loginok")) {
        ui->stackedWidget->setCurrentWidget(ui->chatPage);
        appendLine(QStringLiteral("*** 已进入聊天室，昵称：%1").arg(json.value(QStringLiteral("user")).toString()));
        return;
    }

    if (type == QLatin1String("error")) {
        const QString text = json.value(QStringLiteral("text")).toString();
        QMessageBox::warning(this, QStringLiteral("提示"), text);
        m_chatClient->disconnectFromServer();
        return;
    }

    if (type == QLatin1String("userlist")) {
        ui->userlistWidget->clear();
        const QJsonArray users = json.value(QStringLiteral("users")).toArray();
        for (const QJsonValue &value : users)
            ui->userlistWidget->addItem(value.toString());
        return;
    }

    if (type == QLatin1String("message")) {
        appendLine(QStringLiteral("%1：%2")
                       .arg(json.value(QStringLiteral("from")).toString(),
                            json.value(QStringLiteral("text")).toString()));
        return;
    }

    if (type == QLatin1String("private")) {
        appendLine(QStringLiteral("[私聊] %1 → %2：%3")
                       .arg(json.value(QStringLiteral("from")).toString(),
                            json.value(QStringLiteral("to")).toString(),
                            json.value(QStringLiteral("text")).toString()));
        return;
    }

    if (type == QLatin1String("system")) {
        appendLine(QStringLiteral("*** %1").arg(json.value(QStringLiteral("text")).toString()));
        return;
    }
}

// ---------------- 发送 ----------------
void MainWindow::on_save_bt_clicked()
{
    const QString text = ui->savelineEdit->text().trimmed();
    if (text.isEmpty())
        return;

    if (!m_chatClient->isConnected()) {
        QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("尚未连接到服务器"));
        return;
    }

    m_chatClient->sendMessage(text);
    ui->savelineEdit->clear();
    ui->savelineEdit->setFocus();
}

void MainWindow::on_logout_bt_clicked()
{
    m_chatClient->logout();               // 先告诉服务器我退了
    m_chatClient->disconnectFromServer();

    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->userlistWidget->clear();
    ui->romtextEdit->clear();
}

void MainWindow::onUserListMenu(const QPoint &pos)
{
    QListWidgetItem *item = ui->userlistWidget->itemAt(pos);
    if (!item)
        return;

    const QString target = item->text();

    bool ok = false;
    const QString text = QInputDialog::getText(this, QStringLiteral("发送私聊"),
                                               QStringLiteral("发给 %1 的消息：").arg(target),
                                               QLineEdit::Normal, QString(), &ok);
    if (ok && !text.trimmed().isEmpty())
        m_chatClient->sendPrivateMessage(target, text.trimmed());
}
