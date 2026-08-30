#ifndef CORECLIENT_H
#define CORECLIENT_H

#include <QString>
#include <QStringList>

struct CoreStatus
{
    bool ok = false;
    QString error;
    QString usbHci;
    QString adapterId;
    QString address;
    QString appearsAs;
    QString hostStack;
    QString bleChip;
    QString bleRole;
    QStringList bleFeatures;
    QString classicChip;
    QString classicRole;
    QStringList classicFeatures;
};

class CoreClient
{
public:
    static QString findExecutable();
    static CoreStatus fetchStatus();
};

#endif
