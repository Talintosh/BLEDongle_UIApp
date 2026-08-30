#include "identitymark.h"

#include <QPainter>
#include <QPaintEvent>

IdentityMark::IdentityMark(QWidget *parent)
    : QWidget(parent)
    , m_ble(QColor(0x0F, 0x76, 0x6E))
    , m_classic(QColor(0x9A, 0x34, 0x12))
{
    setAttribute(Qt::WA_OpaquePaintEvent, false);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedSize(36, 28);
}

void IdentityMark::setRadioColors(const QColor &ble, const QColor &classic)
{
    if (m_ble == ble && m_classic == classic) {
        return;
    }
    m_ble = ble;
    m_classic = classic;
    update();
}

void IdentityMark::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);

    const QRectF bounds = QRectF(rect()).adjusted(3.0, 3.0, -3.0, -3.0);
    const qreal barHeight = 3.0;
    const qreal tickWidth = 3.5;
    const qreal gap = 6.0;
    const qreal tickHeight = bounds.height() - barHeight - 3.0;

    painter.setBrush(palette().color(QPalette::Mid));
    painter.drawRoundedRect(
        QRectF(bounds.left(), bounds.bottom() - barHeight, bounds.width(), barHeight),
        1.0,
        1.0);

    const qreal pairWidth = tickWidth * 2.0 + gap;
    const qreal x0 = bounds.center().x() - pairWidth / 2.0;

    painter.setBrush(m_ble);
    painter.drawRoundedRect(QRectF(x0, bounds.top(), tickWidth, tickHeight), 1.0, 1.0);

    painter.setBrush(m_classic);
    painter.drawRoundedRect(
        QRectF(x0 + tickWidth + gap, bounds.top(), tickWidth, tickHeight), 1.0, 1.0);
}
