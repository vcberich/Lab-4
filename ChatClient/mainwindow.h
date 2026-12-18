#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QJsonObject>
#include "chatclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_login_bt_clicked();

    void on_save_bt_clicked();

    void on_logout_bt_clicked();

    void connectedToServer();
    void disconnectedFromServer();
    void messageReceived(const QJsonObject &json);
    void onSocketError(const QString &message);

    // 在用户列表上右键给某个人发私聊（选做）
    void onUserListMenu(const QPoint &pos);

private:
    void appendLine(const QString &text);
    void resetLoginButton();

    Ui::MainWindow *ui;

    ChatClient *m_chatClient;
    QString m_pendingName;      // 登录页填的昵称，等连上服务器后再发出去
};
#endif // MAINWINDOW_H
