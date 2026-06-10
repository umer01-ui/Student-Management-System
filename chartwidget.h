#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QColor>

struct ChartBar {
    QString label;
    double  value;
    QColor  color;
};

struct ChartSlice {
    QString label;
    double  value;
    QColor  color;
};

class BarChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BarChartWidget(QWidget *parent = nullptr);
    void setData(const QVector<ChartBar> &bars, const QString &title = "");

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QVector<ChartBar> m_bars;
    QString           m_title;
};

class PieChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PieChartWidget(QWidget *parent = nullptr);
    void setData(const QVector<ChartSlice> &slices, const QString &title = "");

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QVector<ChartSlice> m_slices;
    QString             m_title;
};

#endif