#include "mainwindow.h"
#include "brand.h"
#include "i18n.h"
#include "ui_mainwindow.h"

#include <QActionGroup>
#include <QEvent>
#include <QFont>
#include <QFontDatabase>
#include <QIcon>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    const QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    ui->hostAdapterValue->setFont(mono);
    ui->hostAddressValue->setFont(mono);

    setupMenus();
    applyTheme();
    refreshFromCore();
    retranslate();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeEvent(QEvent *event)
{
    QMainWindow::changeEvent(event);
    switch (event->type()) {
    case QEvent::PaletteChange:
        applyTheme();
        break;
    case QEvent::LanguageChange:
        retranslate();
        break;
    default:
        break;
    }
}

void MainWindow::setupMenus()
{
    m_fileMenu = menuBar()->addMenu(QString());
    m_quitAction = m_fileMenu->addAction(QString(), this, &QWidget::close);
    m_quitAction->setShortcut(QKeySequence::Quit);

    m_languageMenu = menuBar()->addMenu(QString());
    m_languageGroup = new QActionGroup(this);
    m_languageGroup->setExclusive(true);

    m_systemLocaleAction = m_languageMenu->addAction(QString());
    m_systemLocaleAction->setCheckable(true);
    m_systemLocaleAction->setData(QString());
    m_languageGroup->addAction(m_systemLocaleAction);

    m_languageMenu->addSeparator();
    for (const LanguageOption &language : I18n::languages()) {
        auto *action = m_languageMenu->addAction(language.nativeName);
        action->setCheckable(true);
        action->setData(language.code);
        m_languageGroup->addAction(action);
    }

    connect(m_languageGroup, &QActionGroup::triggered, this, [this](QAction *action) {
        setLanguage(action->data().toString());
    });

    m_helpMenu = menuBar()->addMenu(QString());
    m_aboutAction = m_helpMenu->addAction(QString(), this, &MainWindow::showAbout);

    const QString current = I18n::instance().currentLanguage();
    for (QAction *action : m_languageGroup->actions()) {
        if (action->data().toString() == current) {
            action->setChecked(true);
            break;
        }
    }
}

void MainWindow::retranslate()
{
    ui->retranslateUi(this);
    setWindowTitle(tr("Bluetooth Master"));
    m_fileMenu->setTitle(tr("&File"));
    m_quitAction->setText(tr("&Quit"));
    m_languageMenu->setTitle(tr("&Language"));
    m_systemLocaleAction->setText(tr("System default"));
    m_helpMenu->setTitle(tr("&Help"));
    m_aboutAction->setText(tr("&About Bluetooth Master"));
    applyStatus();
}

void MainWindow::setLanguage(const QString &localeCode)
{
    I18n::instance().apply(localeCode);
    I18n::saveLanguage(localeCode);
}

void MainWindow::applyTheme()
{
    const bool dark = Brand::isDark(palette());
    ui->identityMark->setRadioColors(Brand::ble(dark), Brand::classic(dark));
    setStyleSheet(Brand::styleSheet(dark));
    setWindowIcon(QIcon(ui->identityMark->grab()));
}

void MainWindow::showAbout()
{
    QMessageBox::about(
        this,
        tr("About Bluetooth Master"),
        tr("<p><b>Bluetooth Master</b></p>"
           "<p>Configuration for a dual-radio USB dongle.</p>"
           "<p>The host sees one USB HCI function and one dual-mode adapter. "
           "BLE and Classic are separate chips behind that function. "
           "Pairing, GATT, and audio profiles run on the host (BlueZ / PipeWire).</p>"
           "<p>This window is the UI. Core functions run in the console program.</p>"));
}

void MainWindow::refreshFromCore()
{
    m_status = CoreClient::fetchStatus();
}

void MainWindow::applyStatus()
{
    ui->usbStatusLabel->setText(usbHciText());
    ui->hostAdapterValue->setText(displayOrDash(m_status.adapterId));
    ui->hostAddressValue->setText(displayOrDash(m_status.address));
    ui->hostAppearsValue->setText(appearsAsText());
    ui->hostStackValue->setText(hostStackText());
    ui->bleChipValue->setText(displayOrDash(m_status.bleChip));
    ui->bleRoleValue->setText(bleRoleText());
    ui->bleFeaturesValue->setText(m_status.bleFeatures.join(QStringLiteral(", ")));
    ui->classicChipValue->setText(displayOrDash(m_status.classicChip));
    ui->classicRoleValue->setText(classicRoleText());
    ui->classicFeaturesValue->setText(m_status.classicFeatures.join(QStringLiteral(", ")));
    statusBar()->showMessage(coreStatusText());
}

QString MainWindow::displayOrDash(const QString &value) const
{
    return value.isEmpty() ? QStringLiteral("—") : value;
}

QString MainWindow::usbHciText() const
{
    if (!m_status.ok) {
        if (m_status.error == QLatin1String("not_found")) {
            return tr("USB HCI: core program not found");
        }
        return tr("USB HCI: core program failed");
    }
    if (m_status.usbHci == QLatin1String("present")) {
        return tr("USB HCI: present");
    }
    return tr("USB HCI: not detected");
}

QString MainWindow::appearsAsText() const
{
    if (m_status.appearsAs == QLatin1String("dual_mode_le_bredr")) {
        return tr("One dual-mode controller (LE + BR/EDR)");
    }
    return displayOrDash(m_status.appearsAs);
}

QString MainWindow::hostStackText() const
{
    if (m_status.hostStack == QLatin1String("bluez_pipewire")) {
        return tr("BlueZ / PipeWire (this PC)");
    }
    return displayOrDash(m_status.hostStack);
}

QString MainWindow::bleRoleText() const
{
    if (m_status.bleRole == QLatin1String("ble_controller")) {
        return tr("BLE controller");
    }
    return displayOrDash(m_status.bleRole);
}

QString MainWindow::classicRoleText() const
{
    if (m_status.classicRole == QLatin1String("bredr_controller")) {
        return tr("BR/EDR controller");
    }
    return displayOrDash(m_status.classicRole);
}

QString MainWindow::coreStatusText() const
{
    if (!m_status.ok) {
        if (m_status.error == QLatin1String("not_found")) {
            return tr("Core program not found. Build BLEDongle_ConsoleApp or add it to PATH.");
        }
        return tr("Core program failed.");
    }
    return tr("Host stack is on this PC. The dongle presents one dual-mode controller.");
}
