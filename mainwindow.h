#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "zlgcan_x64/zlgcan.h"
#include <QMainWindow>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_buttonConnect_clicked();

    void on_buttonDisconnect_clicked();

private:
    Ui::MainWindow *ui;
    UINT chnReady;
    DEVICE_HANDLE devHandle;
    CHANNEL_HANDLE chnHandle;
    ZCAN_CHANNEL_INIT_CONFIG cfg;
};
#endif // MAINWINDOW_H
