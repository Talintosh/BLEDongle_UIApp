#include "coreclient.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QStandardPaths>

static bool isRunnable(const QString &path)
{
    return !path.isEmpty() && QFileInfo::exists(path) && QFileInfo(path).isExecutable();
}

QString CoreClient::findExecutable()
{
    const QString fromEnv = qEnvironmentVariable("BLEDONGLE_CONSOLE");
    if (isRunnable(fromEnv)) {
        return fromEnv;
    }

#ifdef BLEDONGLE_CONSOLE_EXECUTABLE
    const QString fromBuild = QString::fromUtf8(BLEDONGLE_CONSOLE_EXECUTABLE);
    if (isRunnable(fromBuild)) {
        return fromBuild;
    }
#endif

    const QString appDir = QCoreApplication::applicationDirPath();
    const QString beside = appDir + QStringLiteral("/BLEDongle_ConsoleApp");
    if (isRunnable(beside)) {
        return beside;
    }

    QDir dir(appDir);
    const QString kit = dir.dirName();
    if (dir.cdUp() && dir.cdUp() && dir.cdUp()) {
        const QString sibling = dir.filePath(
            QStringLiteral("BLEDongle_ConsoleApp/build/%1/BLEDongle_ConsoleApp").arg(kit));
        if (isRunnable(sibling)) {
            return sibling;
        }
    }

    const QString onPath =
        QStandardPaths::findExecutable(QStringLiteral("BLEDongle_ConsoleApp"));
    if (isRunnable(onPath)) {
        return onPath;
    }

    return {};
}

static QStringList jsonStringList(const QJsonValue &value)
{
    QStringList list;
    const QJsonArray array = value.toArray();
    list.reserve(array.size());
    for (const QJsonValue &item : array) {
        list.append(item.toString());
    }
    return list;
}

CoreStatus CoreClient::fetchStatus()
{
    CoreStatus status;
    const QString program = findExecutable();
    if (program.isEmpty()) {
        status.error = QStringLiteral("not_found");
        return status;
    }

    QProcess process;
    process.start(program, {QStringLiteral("status"), QStringLiteral("--json")});
    if (!process.waitForFinished(3000) || process.exitStatus() != QProcess::NormalExit
        || process.exitCode() != 0) {
        status.error = QStringLiteral("failed");
        return status;
    }

    QJsonParseError parseError;
    const QJsonDocument document =
        QJsonDocument::fromJson(process.readAllStandardOutput(), &parseError);
    if (!document.isObject()) {
        status.error = QStringLiteral("failed");
        return status;
    }

    const QJsonObject root = document.object();
    const QJsonObject host = root.value(QStringLiteral("hostAdapter")).toObject();
    const QJsonObject ble = root.value(QStringLiteral("ble")).toObject();
    const QJsonObject classic = root.value(QStringLiteral("classic")).toObject();

    status.ok = true;
    status.usbHci = root.value(QStringLiteral("usbHci")).toString();
    status.adapterId = host.value(QStringLiteral("id")).toString();
    status.address = host.value(QStringLiteral("address")).toString();
    status.appearsAs = host.value(QStringLiteral("appearsAs")).toString();
    status.hostStack = host.value(QStringLiteral("hostStack")).toString();
    status.bleChip = ble.value(QStringLiteral("chip")).toString();
    status.bleRole = ble.value(QStringLiteral("role")).toString();
    status.bleFeatures = jsonStringList(ble.value(QStringLiteral("features")));
    status.classicChip = classic.value(QStringLiteral("chip")).toString();
    status.classicRole = classic.value(QStringLiteral("role")).toString();
    status.classicFeatures = jsonStringList(classic.value(QStringLiteral("features")));
    return status;
}
