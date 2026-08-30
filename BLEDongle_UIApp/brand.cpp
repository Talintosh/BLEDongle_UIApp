#include "brand.h"

QString Brand::styleSheet(bool dark)
{
    const QString bleAccent = dark ? QStringLiteral("#2DD4BF") : QStringLiteral("#0F766E");
    const QString classicAccent = dark ? QStringLiteral("#E8B86D") : QStringLiteral("#9A3412");
    const QString bleWash = dark ? QStringLiteral("rgba(45, 212, 191, 0.10)")
                                 : QStringLiteral("rgba(15, 118, 110, 0.08)");
    const QString classicWash = dark ? QStringLiteral("rgba(232, 184, 109, 0.10)")
                                     : QStringLiteral("rgba(154, 52, 18, 0.08)");

    return QStringLiteral(
               "QLabel#titleLabel {"
               "  font-size: 16px;"
               "  font-weight: 600;"
               "}"
               "QLabel#usbStatusLabel {"
               "  color: palette(placeholder-text);"
               "}"
               "QFrame#blePanel, QFrame#classicPanel {"
               "  border: 1px solid palette(mid);"
               "  border-radius: 4px;"
               "  padding: 8px;"
               "}"
               "QFrame#blePanel {"
               "  background-color: %1;"
               "  border-left: 3px solid %2;"
               "}"
               "QFrame#classicPanel {"
               "  background-color: %3;"
               "  border-left: 3px solid %4;"
               "}"
               "QLabel#bleHeading {"
               "  font-weight: 600;"
               "  color: %2;"
               "}"
               "QLabel#classicHeading {"
               "  font-weight: 600;"
               "  color: %4;"
               "}"
               "QLabel#bleSubtitle, QLabel#classicSubtitle {"
               "  color: palette(placeholder-text);"
               "}"
               "QLabel#hostNoteLabel {"
               "  color: palette(placeholder-text);"
               "}")
        .arg(bleWash, bleAccent, classicWash, classicAccent);
}
