#include "mainwindow.h"
#include "i18n.h"

#include <QApplication>
#include <QSettings>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Bluetooth Master"));
    QApplication::setApplicationVersion(QStringLiteral("0.1.0"));
    QApplication::setOrganizationName(QStringLiteral("Bluetooth Master"));

    I18n::instance().apply(QSettings().value(QStringLiteral("locale")).toString());

    MainWindow w;
    w.show();
    return QApplication::exec();
}
