#ifndef IDENTITYMARK_H
#define IDENTITYMARK_H

#include <QColor>
#include <QWidget>

class IdentityMark : public QWidget
{
    Q_OBJECT

public:
    explicit IdentityMark(QWidget *parent = nullptr);

    void setRadioColors(const QColor &ble, const QColor &classic);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QColor m_ble;
    QColor m_classic;
};

#endif
