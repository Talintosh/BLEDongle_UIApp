#ifndef BRAND_H
#define BRAND_H

#include <QColor>
#include <QPalette>
#include <QString>

namespace Brand {

inline bool isDark(const QPalette &palette)
{
    return palette.color(QPalette::Window).lightness() < 128;
}

inline QColor ble(bool dark)
{
    return dark ? QColor(0x2D, 0xD4, 0xBF) : QColor(0x0F, 0x76, 0x6E);
}

inline QColor classic(bool dark)
{
    return dark ? QColor(0xE8, 0xB8, 0x6D) : QColor(0x9A, 0x34, 0x12);
}

QString styleSheet(bool dark);

}

#endif
