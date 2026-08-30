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

    const QString current = I18n::instance().currentCode();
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
    statusBar()->showMessage(
        tr("Host stack is on this PC. The dongle presents one dual-mode controller."));
}

void MainWindow::setLanguage(const QString &localeCode)
{
    I18n::instance().apply(localeCode);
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
           "Pairing, GATT, and audio profiles run on the host (BlueZ / PipeWire).</p>"));
}
