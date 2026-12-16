
#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QColor>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QPainter>

class ChartWidget : public QWidget
{
public:

    enum ChartType
    {
        BarChart,
        DonutChart
    };

    explicit ChartWidget(QWidget *parent = nullptr);

    void setChartType(ChartType type);

    void setTitle(const QString& title);

    void setData(
        const QStringList& labels,
        const QVector<int>& values,
        const QVector<QColor>& colors);

    void setDarkMode(bool enabled);

    QSize sizeHint() const override;

    QSize minimumSizeHint() const override;

protected:

    void paintEvent(QPaintEvent *event) override;

private:

    ChartType chartType;

    QString chartTitle;

    QStringList chartLabels;

    QVector<int> chartValues;

    QVector<QColor> chartColors;

    bool darkMode;

    void drawBarChart(
        QPainter& painter,
        const QRectF& area);

    void drawDonutChart(
        QPainter& painter,
        const QRectF& area);

    void drawEmptyState(
        QPainter& painter,
        const QRectF& area);

    QColor backgroundColor() const;

    QColor textColor() const;

    QColor secondaryTextColor() const;

    QColor gridColor() const;
};

#endif
