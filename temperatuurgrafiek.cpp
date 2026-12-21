#include "temperatuurgrafiek.h"
#include <algorithm>
#include <QPainter>
#include <QPainterPath>

temperatuurGrafiek::temperatuurGrafiek(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(140);
}

void temperatuurGrafiek::setTemperaturen(const QVector<double> &waarden)
{
    m_temperaturen = waarden;
    if (m_temperaturen.size() > 12) {
        m_temperaturen = m_temperaturen.mid(m_temperaturen.size() - 12);
    }
    update();
}

void temperatuurGrafiek::voegMetingToe(double temperatuur)
{
    m_temperaturen.append(temperatuur);
    if (m_temperaturen.size() > 12) {
        m_temperaturen.removeFirst();
    }
    update();
}
/* Vereiste 39: 39. at least 4 useful const references for functions
 in deze functie paintEvent geven we al 1 functie parameter mee als const, namelijk QRectF plotRect. Daarnaast is QVector waarden ook 1
 de klasse basisplaats en weerscherm bevatten respectievelijk, string nieuweNaam en QString tekst.*/
void temperatuurGrafiek::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    const QRectF plotRect = rect().adjusted(42, 16, -16, -28);
    painter.drawRect(plotRect);

    if (m_temperaturen.size() < 2) {
        painter.drawText(rect(), Qt::AlignCenter, "Nog onvoldoende meetpunten voor 12u-grafiek");
        return;
    }

    auto [minIt, maxIt] = std::minmax_element(m_temperaturen.begin(), m_temperaturen.end());
    double minTemp = std::floor(*minIt) - 1.0;
    double maxTemp = std::ceil(*maxIt) + 1.0;
    if (maxTemp <= minTemp) {
        maxTemp = minTemp + 1.0;
    }

    // Y-as labels (min / max)
    painter.drawText(QRectF(0, plotRect.top() - 8, 38, 16), Qt::AlignRight, QString::number(maxTemp, 'f', 0) + "°");
    painter.drawText(QRectF(0, plotRect.bottom() - 8, 38, 16), Qt::AlignRight, QString::number(minTemp, 'f', 0) + "°");

    // X-as labels
    painter.drawText(QRectF(plotRect.left(), plotRect.bottom() + 4, 80, 18), Qt::AlignLeft, "-12u");
    painter.drawText(QRectF(plotRect.right() - 40, plotRect.bottom() + 4, 40, 18), Qt::AlignRight, "Nu");

    QPainterPath pad;
    const int n = m_temperaturen.size();
    for (int i = 0; i < n; ++i) {
        double xRatio = (n == 1) ? 0.0 : static_cast<double>(i) / static_cast<double>(n - 1);
        double yRatio = (m_temperaturen[i] - minTemp) / (maxTemp - minTemp);

        qreal x = plotRect.left() + xRatio * plotRect.width();
        qreal y = plotRect.bottom() - yRatio * plotRect.height();

        if (i == 0) {
            pad.moveTo(x, y);
        } else {
            pad.lineTo(x, y);
        }
    }

    QPen pen(palette().highlight().color(), 2);
    painter.strokePath(pad, pen);
}
