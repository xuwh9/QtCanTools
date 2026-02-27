#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , chnReady(STATUS_ERR)
    , devHandle(INVALID_DEVICE_HANDLE)
    , chnHandle(INVALID_DEVICE_HANDLE)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    if (chnHandle != INVALID_CHANNEL_HANDLE) {
        chnHandle = INVALID_CHANNEL_HANDLE;
    }
    if (devHandle != INVALID_DEVICE_HANDLE) {
        ZCAN_CloseDevice(devHandle);
        devHandle = INVALID_DEVICE_HANDLE;
    }
    delete ui;
}

void MainWindow::on_buttonConnect_clicked()
{
    // 1. 打开设备
    devHandle = ZCAN_OpenDevice(3, 0, 0);
    if (devHandle == INVALID_DEVICE_HANDLE) {
        QMessageBox::critical(this, "ERROR", "打开设备失败");
        return;
    }
    // 2. 设置通道和波特率参数
    QString chn;
    QString baud;
    if (ui->comboBoxChn->currentText() == "can1") {
        chn = "0/baud_rate";
    } else if (ui->comboBoxChn->currentText() == "can2") {
        chn = "1/baud_rate";
    }
    if (ui->comboBoxBaud->currentText() == "250") {
        baud = "250000";
    } else if (ui->comboBoxBaud->currentText() == "500") {
        baud = "500000";
    }
    chnReady = ZCAN_SetValue(devHandle, chn.toUtf8().constData(), baud.toUtf8().constData());
    if (chnReady != STATUS_OK) {
        QMessageBox::critical(this, "ERROR", "参数设置失败");
        return;
    }
    // 3. 初始化通道
    memset(&cfg, 0, sizeof(cfg));
    cfg.can_type = TYPE_CAN;
    cfg.can.filter = 0;
    cfg.can.mode = 0;               //正常模式, 1 为只听模式
    cfg.can.acc_code = 0;
    cfg.can.acc_mask = 0xffffffff;  // 接受所有信息
    chnHandle = ZCAN_InitCAN(devHandle, 0, &cfg);
    if (chnHandle == INVALID_CHANNEL_HANDLE) {
        QMessageBox::critical(this, "ERROR", QString("通道 %1 初始化失败").arg(chn));
        return;
    }
    // 4. 启动通道
    chnReady = ZCAN_StartCAN(chnHandle);
    if (chnReady != STATUS_OK) {
        QMessageBox::critical(this, "ERROR", QString("通道 %1 连接失败").arg(chn));
        return;
    }

    ui->buttonConnect->setEnabled(false);
    ui->buttonDisconnect->setEnabled(true);
    ui->comboBoxChn->setEnabled(false);
    ui->comboBoxBaud->setEnabled(false);
}


void MainWindow::on_buttonDisconnect_clicked()
{
    if (chnHandle != INVALID_CHANNEL_HANDLE) {
        chnHandle = INVALID_CHANNEL_HANDLE;
    }

    if (devHandle != INVALID_DEVICE_HANDLE) {
        if (ZCAN_CloseDevice(devHandle) != STATUS_OK) {
            QMessageBox::critical(this, "ERROR", QString("设备关断异常"));
            return;
        }
        devHandle = INVALID_DEVICE_HANDLE;
    }
    ui->buttonConnect->setEnabled(true);
    ui->buttonDisconnect->setEnabled(false);
    ui->comboBoxChn->setEnabled(true);
    ui->comboBoxBaud->setEnabled(true);
}

