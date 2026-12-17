#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "chatserver.h"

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
    void on_StartStop_bt_clicked();

public slots:
    void logMessage(const QString &msg);

private:
    Ui::MainWindow *ui;

    ChatServer  *m_cahtServer;



};
#endif // MAINWINDOW_H
