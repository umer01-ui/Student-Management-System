#include "chartwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <cmath>

BarChartWidget::BarChartWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(220, 180);
}

void BarChartWidget::setData(const QVector<ChartBar> &bars, const QString &title)
{
    m_bars  = bars;
    m_title = title;
    update();
}

void BarChartWidget::paintEvent(QPaintEvent *)
{
    if (m_bars.isEmpty()) return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    
    const int W = width(), H = height();
    const int top    = m_title.isEmpty() ? 10 : 28;
    const int bottom = 36;
    const int left   = 30;
    const int right  = 10;
    const int chartH = H - top - bottom;
    const int chartW = W - left - right;
    

    if (!m_title.isEmpty()) {
        p.setPen(QColor(30, 30, 40));
        p.setFont(QFont("Segoe UI", 10, QFont::Bold));
        p.drawText(0, 0, W, 24, Qt::AlignCenter, m_title);
    }

    double maxVal = 1.0;
    for (auto &b : m_bars) maxVal = qMax(maxVal, b.value);
    

    p.setPen(QPen(QColor(220, 220, 230), 0.5));
    for (int i = 1; i <= 4; i++) {
        int y = top + chartH - (int)(chartH * i / 4.0);
        p.drawLine(left, y, W - right, y);
        p.setPen(QColor(160, 160, 170));
        p.setFont(QFont("Segoe UI", 7));
        p.drawText(0, y - 7, left - 2, 14, Qt::AlignRight | Qt::AlignVCenter,
                   QString::number((int)(maxVal * i / 4)));
        p.setPen(QPen(QColor(220, 220, 230), 0.5));
    }
    

    const int n = m_bars.size();
    const int gap  = 6;
    const int barW = (chartW - gap * (n + 1)) / n;
    
    for (int i = 0; i < n; i++) {
        int barH   = (maxVal > 0) ? (int)(chartH * m_bars[i].value / maxVal) : 0;
        int x      = left + gap * (i + 1) + barW * i;
        int y      = top + chartH - barH;

        p.setPen(Qt::NoPen);
        p.setBrush(m_bars[i].color);
        QPainterPath path;
        path.addRoundedRect(x, y, barW, barH, 4, 4);
        p.drawPath(path);
        

        if (m_bars[i].value > 0) {
            p.setPen(QColor(255, 255, 255));
            p.setFont(QFont("Segoe UI", 8, QFont::Bold));
            p.drawText(x, y + 2, barW, 18, Qt::AlignCenter,
                       QString::number((int)m_bars[i].value));
        }
        

        p.setPen(QColor(80, 80, 100));
        p.setFont(QFont("Segoe UI", 8));
        p.drawText(x, top + chartH + 4, barW, 18, Qt::AlignCenter, m_bars[i].label);
    }

    p.setPen(QPen(QColor(200, 200, 210), 1));
    p.drawLine(left, top, left, top + chartH);
    p.drawLine(left, top + chartH, W - right, top + chartH);
}

PieChartWidget::PieChartWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(200, 180);
}

void PieChartWidget::setData(const QVector<ChartSlice> &slices, const QString &title)
{
    m_slices = slices;
    m_title  = title;
    update();
}

void PieChartWidget::paintEvent(QPaintEvent *)
{
    if (m_slices.isEmpty()) return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    
    const int W = width(), H = height();
    

    int titleH = 0;
    if (!m_title.isEmpty()) {
        titleH = 22;
        p.setPen(QColor(30, 30, 40));
        p.setFont(QFont("Segoe UI", 10, QFont::Bold));
        p.drawText(0, 0, W, titleH, Qt::AlignCenter, m_title);
    }
    
    double total = 0;
    for (auto &s : m_slices) total += s.value;
    if (total == 0) return;

    const int legendH = (int)m_slices.size() * 18 + 6;
    const int pieDiam = qMin(W - 20, H - titleH - legendH - 16);
    const int cx = W / 2, cy = titleH + 8 + pieDiam / 2;
    const int r  = pieDiam / 2;
    const int ri = (int)(r * 0.58);
    
    double angle = -90.0;
    for (auto &s : m_slices) {
        double span = 360.0 * s.value / total;
        p.setPen(QPen(Qt::white, 2));
        p.setBrush(s.color);
        p.drawPie(cx - r, cy - r, pieDiam, pieDiam,
                  (int)(angle * 16), (int)(span * 16));
        angle += span;
    }
    

    p.setPen(Qt::NoPen);
    p.setBrush(palette().color(QPalette::Window));
    p.drawEllipse(cx - ri, cy - ri, ri * 2, ri * 2);
    

    double maxVal = 0; int maxIdx = 0;
    for (int i = 0; i < m_slices.size(); i++)
        if (m_slices[i].value > maxVal) { maxVal = m_slices[i].value; maxIdx = i; }
        
    p.setPen(QColor(30, 30, 40));
    p.setFont(QFont("Segoe UI", 11, QFont::Bold));
    p.drawText(cx - ri, cy - ri, ri * 2, ri * 2, Qt::AlignCenter,
               QString::number((int)(maxVal / total * 100)) + "%");
               

    int ly = cy + r + 10;
    p.setFont(QFont("Segoe UI", 8));
    int lx = 10;
    for (auto &s : m_slices) {
        p.setBrush(s.color);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(lx, ly + 3, 10, 10, 2, 2);
        p.setPen(QColor(60, 60, 80));
        p.drawText(lx + 14, ly, 200, 16, Qt::AlignVCenter,
                   QString("%1  %2").arg(s.label).arg((int)s.value));
        ly += 17;
    }
}