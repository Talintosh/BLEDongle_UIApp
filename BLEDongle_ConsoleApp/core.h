#ifndef CORE_H
#define CORE_H

#include <QString>
#include <QStringList>

struct RadioInfo
{
    QString chip;
    QString role;
    QStringList features;
};

struct Snapshot
{
    QString usbHci;
    QString adapterId;
    QString address;
    QString appearsAs;
    QString hostStack;
    RadioInfo ble;
    RadioInfo classic;
};

Snapshot currentSnapshot();
QString snapshotToJson(const Snapshot &snapshot);
QString snapshotToText(const Snapshot &snapshot);

#endif
