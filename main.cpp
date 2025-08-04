#include <QTranslator>
#include "WindowLockScreenForm.h"
#include "SingleApplication.h"

int main(int argc, char *argv[]) {
    SingleApplication a(argc, argv);
    QTranslator translator;
    if (!translator.load(":/language/mylang.qm")) {
        return 1;
    }
    QApplication::installTranslator(&translator);

    if (a.isRunning()) return 0;

    WindowLockScreenForm windowLockScreenForm;
    a.setWidget(&windowLockScreenForm);
    return QApplication::exec();
}
