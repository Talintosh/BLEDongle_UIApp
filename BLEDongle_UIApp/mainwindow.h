#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "coreclient.h"

#include <QMainWindow>

class QAction;
class QActionGroup;
class QMenu;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void changeEvent(QEvent *event) override;

private:
    void setupMenus();
    void retranslate();
    void applyTheme();
    void showAbout();
    void setLanguage(const QString &localeCode);
    void refreshFromCore();
    void applyStatus();
    QString displayOrDash(const QString &value) const;
    QString usbHciText() const;
    QString appearsAsText() const;
    QString hostStackText() const;
    QString bleRoleText() const;
    QString classicRoleText() const;
    QString coreStatusText() const;

    Ui::MainWindow *ui;
    CoreStatus m_status;
    QMenu *m_fileMenu = nullptr;
    QAction *m_quitAction = nullptr;
    QMenu *m_languageMenu = nullptr;
    QAction *m_systemLocaleAction = nullptr;
    QActionGroup *m_languageGroup = nullptr;
    QMenu *m_helpMenu = nullptr;
    QAction *m_aboutAction = nullptr;
};
#endif
