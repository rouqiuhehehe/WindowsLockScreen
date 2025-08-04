//
// Created by 115282 on 2023/8/21.
//

#ifndef QT_PROJECT__MYFORM_H_
#define QT_PROJECT__MYFORM_H_

#include <QWidget>
#include <QSystemTrayIcon>
#include <QAbstractButton>
QT_BEGIN_NAMESPACE

namespace Ui
{
    class WindowLockScreenForm;
}

QT_END_NAMESPACE

class WindowLockScreenForm final : public QWidget
{
    Q_OBJECT

public:
    explicit WindowLockScreenForm(QWidget* parent = nullptr);
    ~WindowLockScreenForm() override;

protected:
    void changeEvent(QEvent* event) override;

private slots:
    void buttonClickHandler(QAbstractButton*);
    void trayIconActive(QSystemTrayIcon::ActivationReason reason);

private:
    void startTask();
    void stopTask();
    static void exitTask();
    void initTrayIcon();

    Ui::WindowLockScreenForm* ui;
    QSystemTrayIcon* trayIcon;

    constexpr static auto APP_TITLE = "windowsLockScreen By burzum";

    bool state = false;
};

#endif //QT_PROJECT__MYFORM_H_
