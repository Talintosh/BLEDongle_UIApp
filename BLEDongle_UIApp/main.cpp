#include "mainwindow.h"
#include "i18n.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Bluetooth Master"));
    QApplication::setApplicationVersion(QStringLiteral("0.1.0"));
    QApplication::setOrganizationName(QStringLiteral("Bluetooth Master"));

    I18n::instance().setCatalog(QStringLiteral("BLEDongle_UIApp"));
    I18n::instance().apply(I18n::savedLanguage());

    MainWindow w;
    w.show();
    return QApplication::exec();
}
