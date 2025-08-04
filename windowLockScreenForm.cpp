//
// Created by 115282 on 2023/8/21.
//

// You may need to build the project (run Qt uic code generator) to get "ui_myform.h" resolved

#include "windowLockScreenForm.h"
#include "ui_windowLockScreenForm.h"
#include <QPushButton>
#include <QMenu>
#include "windowsLockScreen.h"

WindowLockScreenForm::WindowLockScreenForm(QWidget *parent)
    :
    QWidget(parent), ui(new Ui::WindowLockScreenForm) {
    ui->setupUi(this);

    WindowsLockScreen::checkAdmin();

    setWindowFlags(
        Qt::Window
        | Qt::WindowSystemMenuHint
        | Qt::WindowMinimizeButtonHint
        | Qt::WindowMaximizeButtonHint
    );
    setWindowTitle(APP_TITLE);

    stopTask();
    initTrayIcon();
}

WindowLockScreenForm::~WindowLockScreenForm() {
    delete ui;
    delete trayIcon;
}

void WindowLockScreenForm::changeEvent(QEvent *event) {
    if (event->type() == QEvent::WindowStateChange && windowState() == Qt::WindowMinimized) {
        hide();
        trayIcon->showMessage("托盘", "dsadas");
    }
}

void WindowLockScreenForm::buttonClickHandler(QAbstractButton *button) {
    if (ui->buttonBox->button(QDialogButtonBox::Ok) == button) {
        if (state) stopTask();
        else startTask();
    } else exitTask();
}

void WindowLockScreenForm::trayIconActive(QSystemTrayIcon::ActivationReason reason) {
    switch (reason) {
        case QSystemTrayIcon::DoubleClick:
            showNormal();
            activateWindow();
            break;
        default:;
    }
}

void WindowLockScreenForm::startTask() {
    WindowsLockScreen::setSec(ui->spinBox->value());
    WindowsLockScreen::run();
    state = true;
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("停止");
    ui->spinBox->setDisabled(true);
}

void WindowLockScreenForm::stopTask() {
    WindowsLockScreen::stop();
    state = false;
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("开始");
    ui->spinBox->setDisabled(false);
}

void WindowLockScreenForm::exitTask() {
    WindowsLockScreen::exit();
    QApplication::quit();
}

void WindowLockScreenForm::initTrayIcon() {
    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon(":/Filosofem.png"));

    trayIcon->setToolTip(APP_TITLE);
    trayIcon->show();

    auto *quitAction = new QAction("退出", this);
    auto *restoreAction = new QAction("最大化", this);
    connect(quitAction, &QAction::triggered, this, &WindowLockScreenForm::exitTask);
    connect(restoreAction, &QAction::triggered, this, &QWidget::showNormal);

    auto *menu = new QMenu(this);
    menu->addAction(restoreAction);
    menu->addSeparator();
    menu->addAction(quitAction);
    trayIcon->setContextMenu(menu);

    connect(trayIcon, &QSystemTrayIcon::activated, this, &WindowLockScreenForm::trayIconActive);
}
