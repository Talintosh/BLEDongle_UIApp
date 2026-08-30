#include "core.h"
#include "console.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

namespace {

QString dash(const QString &value)
{
    return value.isEmpty() ? QStringLiteral("—") : value;
}

QString usbHciLabel(const QString &token)
{
    if (token == QLatin1String("not_detected")) {
        return Console::tr("not detected");
    }
    if (token == QLatin1String("present")) {
        return Console::tr("present");
    }
    return token;
}

QString appearsAsLabel(const QString &token)
{
    if (token == QLatin1String("dual_mode_le_bredr")) {
        return Console::tr("dual-mode (LE + BR/EDR)");
    }
    return token;
}

QString hostStackLabel(const QString &token)
{
    if (token == QLatin1String("bluez_pipewire")) {
        return Console::tr("BlueZ / PipeWire (this PC)");
    }
    return token;
}

QString roleLabel(const QString &token)
{
    if (token == QLatin1String("ble_controller")) {
        return Console::tr("BLE controller");
    }
    if (token == QLatin1String("bredr_controller")) {
        return Console::tr("BR/EDR controller");
    }
    return token;
}

QJsonObject radioToJson(const RadioInfo &radio)
{
    QJsonObject object;
    object.insert(QStringLiteral("chip"), radio.chip);
    object.insert(QStringLiteral("role"), radio.role);
    object.insert(QStringLiteral("features"), QJsonArray::fromStringList(radio.features));
    return object;
}

void writeRadio(QTextStream &out, const QString &heading, const RadioInfo &radio)
{
    out << heading << '\n';
    out << "  " << Console::tr("Chip: %1").arg(dash(radio.chip)) << '\n';
    out << "  " << Console::tr("Role: %1").arg(roleLabel(radio.role)) << '\n';
    out << "  " << Console::tr("Features: %1").arg(radio.features.join(QStringLiteral(", ")))
        << '\n';
}

}

Snapshot currentSnapshot()
{
    Snapshot snapshot;
    snapshot.usbHci = QStringLiteral("not_detected");
    snapshot.appearsAs = QStringLiteral("dual_mode_le_bredr");
    snapshot.hostStack = QStringLiteral("bluez_pipewire");
    snapshot.ble.chip = QStringLiteral("nRF54LM20A");
    snapshot.ble.role = QStringLiteral("ble_controller");
    snapshot.ble.features = {QStringLiteral("LE"), QStringLiteral("Channel Sounding")};
    snapshot.classic.role = QStringLiteral("bredr_controller");
    snapshot.classic.features = {QStringLiteral("EDR"), QStringLiteral("Secure Connections"),
                                 QStringLiteral("eSCO")};
    return snapshot;
}

// Machine-readable form. Values stay as stable tokens; the UI translates them.
QString snapshotToJson(const Snapshot &snapshot)
{
    QJsonObject hostAdapter;
    hostAdapter.insert(QStringLiteral("id"), snapshot.adapterId);
    hostAdapter.insert(QStringLiteral("address"), snapshot.address);
    hostAdapter.insert(QStringLiteral("appearsAs"), snapshot.appearsAs);
    hostAdapter.insert(QStringLiteral("hostStack"), snapshot.hostStack);

    QJsonObject root;
    root.insert(QStringLiteral("usbHci"), snapshot.usbHci);
    root.insert(QStringLiteral("hostAdapter"), hostAdapter);
    root.insert(QStringLiteral("ble"), radioToJson(snapshot.ble));
    root.insert(QStringLiteral("classic"), radioToJson(snapshot.classic));

    return QString::fromUtf8(QJsonDocument(root).toJson(QJsonDocument::Indented));
}

QString snapshotToText(const Snapshot &snapshot)
{
    QString text;
    QTextStream out(&text);
    out << Console::tr("USB HCI: %1").arg(usbHciLabel(snapshot.usbHci)) << '\n';
    out << '\n';
    out << Console::tr("Host adapter") << '\n';
    out << "  " << Console::tr("Adapter: %1").arg(dash(snapshot.adapterId)) << '\n';
    out << "  " << Console::tr("Address: %1").arg(dash(snapshot.address)) << '\n';
    out << "  " << Console::tr("To the host: %1").arg(appearsAsLabel(snapshot.appearsAs)) << '\n';
    out << "  " << Console::tr("Host stack: %1").arg(hostStackLabel(snapshot.hostStack)) << '\n';
    out << '\n';
    writeRadio(out, Console::tr("BLE radio (behind the HCI function)"), snapshot.ble);
    out << '\n';
    writeRadio(out, Console::tr("Classic radio (behind the HCI function)"), snapshot.classic);
    return text;
}
