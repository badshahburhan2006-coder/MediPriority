
#include "chartwidget.h"

#include <QPainter>
#include <QPaintEvent>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QSizePolicy>
#include <QFontMetrics>

#include <algorithm>
#include <numeric>
#include <cmath>

// Constructor

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent)
{
    chartType = BarChart;

    chartTitle = "Chart";

    darkMode = false;

    setMinimumSize(280, 260);

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding);
}

// Change chart type

void ChartWidget::setChartType(ChartType type)
{
    chartType = type;

    update();
}

// Set chart title

void ChartWidget::setTitle(
    const QString& title)
{
    chartTitle = title;

    update();
}

// Set live chart data

void ChartWidget::setData(
    const QStringList& labels,
    const QVector<int>& values,
    const QVector<QColor>& colors)
{
    chartLabels = labels;

    chartValues = values;

    chartColors = colors;

    int count = std::min({
        chartLabels.size(),
        chartValues.size(),
        chartColors.size()
    });

    chartLabels = chartLabels.mid(0, count);

    chartValues.resize(count);

    chartColors.resize(count);

    for (int& value : chartValues)
    {
        value = std::max(0, value);
    }

    update();
}

// Enable or disable dark mode

void ChartWidget::setDarkMode(bool enabled)
{
    darkMode = enabled;

    update();
}

// Preferred widget size

QSize ChartWidget::sizeHint() const
{
    return QSize(480, 320);
}

QSize ChartWidget::minimumSizeHint() const
{
    return QSize(280, 260);
}

// Theme colors

QColor ChartWidget::backgroundColor() const
{
    return darkMode
               ? QColor("#1e293b")
               : QColor("#ffffff");
}

QColor ChartWidget::textColor() const
{
    return darkMode
               ? QColor("#f1f5f9")
               : QColor("#0f172a");
}

QColor ChartWidget::secondaryTextColor() const
{
    return darkMode
               ? QColor("#94a3b8")
               : QColor("#64748b");
}

QColor ChartWidget::gridColor() const
{
    return darkMode
               ? QColor("#334155")
               : QColor("#e2e8f0");
}

// Main painting function

void ChartWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(
        QPainter::Antialiasing, true);

    painter.setRenderHint(
        QPainter::TextAntialiasing, true);

    // Draw rounded chart card

    QRectF card = QRectF(rect())
                      .adjusted(1, 1, -1, -1);

    painter.setPen(
        QPen(gridColor(), 1));

    painter.setBrush(backgroundColor());

    painter.drawRoundedRect(
        card, 14, 14);

    // Draw title

    QFont titleFont("Segoe UI", 12);

    titleFont.setBold(true);

    painter.setFont(titleFont);

    painter.setPen(textColor());

    painter.drawText(
        QRectF(20, 14, width() - 40, 30),
        Qt::AlignLeft | Qt::AlignVCenter,
        chartTitle);

    // Chart drawing area

    QRectF chartArea(
        20,
        58,
        width() - 40,
        height() - 78);

    int total = std::accumulate(
        chartValues.begin(),
        chartValues.end(),
        0);

    if (chartValues.isEmpty() || total == 0)
    {
        drawEmptyState(
            painter, chartArea);

        return;
    }

    if (chartType == BarChart)
    {
        drawBarChart(
            painter, chartArea);
    }
    else
    {
        drawDonutChart(
            painter, chartArea);
    }
}

// Draw bar chart

void ChartWidget::drawBarChart(
    QPainter& painter,
    const QRectF& area)
{
    int count = chartValues.size();

    if (count == 0)
        return;

    int maxValue = *std::max_element(
        chartValues.begin(),
        chartValues.end());

    int step = std::max(
        1,
        static_cast<int>(
            std::ceil(maxValue / 4.0)));

    int axisMaximum = step * 4;

    QRectF plot = area.adjusted(
        36, 22, -8, -35);

    if (plot.width() <= 0 ||
        plot.height() <= 0)
    {
        return;
    }

    painter.setFont(
        QFont("Segoe UI", 9));

    // Horizontal grid lines and Y-axis

    for (int i = 0; i <= 4; i++)
    {
        double y = plot.bottom()
        - (plot.height() * i / 4.0);

        painter.setPen(
            QPen(gridColor(), 1));

        painter.drawLine(
            QPointF(plot.left(), y),
            QPointF(plot.right(), y));

        painter.setPen(
            secondaryTextColor());

        painter.drawText(
            QRectF(
                area.left(),
                y - 10,
                30,
                20),
            Qt::AlignRight |
                Qt::AlignVCenter,
            QString::number(i * step));
    }

    double slotWidth =
        plot.width() / count;

    double barWidth =
        std::min(48.0, slotWidth * 0.55);

    // Draw individual bars

    for (int i = 0; i < count; i++)
    {
        double barHeight =
            (static_cast<double>(
                 chartValues[i])
             / axisMaximum)
            * plot.height();

        double x = plot.left()
                   + i * slotWidth
                   + (slotWidth - barWidth) / 2;

        double y =
            plot.bottom() - barHeight;

        QRectF bar(
            x,
            y,
            barWidth,
            barHeight);

        painter.setPen(Qt::NoPen);

        painter.setBrush(chartColors[i]);

        if (barHeight > 0)
        {
            painter.drawRoundedRect(
                bar, 5, 5);
        }

        // Value above bar

        QFont valueFont("Segoe UI", 10);

        valueFont.setBold(true);

        painter.setFont(valueFont);

        painter.setPen(textColor());

        painter.drawText(
            QRectF(
                x - 10,
                y - 23,
                barWidth + 20,
                20),
            Qt::AlignCenter,
            QString::number(
                chartValues[i]));

        // X-axis label

        painter.setFont(
            QFont("Segoe UI", 9));

        painter.setPen(
            secondaryTextColor());

        painter.drawText(
            QRectF(
                plot.left()
                    + i * slotWidth,
                plot.bottom() + 8,
                slotWidth,
                25),
            Qt::AlignCenter,
            chartLabels[i]);
    }
}

// Draw donut chart

void ChartWidget::drawDonutChart(
    QPainter& painter,
    const QRectF& area)
{
    int total = std::accumulate(
        chartValues.begin(),
        chartValues.end(),
        0);

    if (total <= 0)
        return;

    // Adaptive layout

    bool wideLayout = area.width() >= 380;

    double availableHeight = wideLayout
                                 ? area.height()
                                 : area.height() - 80;

    double diameter = std::min({
        180.0,
        availableHeight - 12,
        wideLayout
            ? area.width() * 0.46
            : area.width() - 20
    });

    if (diameter <= 0)
        return;

    double centerX = wideLayout
                         ? area.left() + diameter / 2 + 5
                         : area.center().x();

    double centerY = wideLayout
                         ? area.center().y()
                         : area.top() + diameter / 2 + 5;

    QRectF circle(
        centerX - diameter / 2,
        centerY - diameter / 2,
        diameter,
        diameter);

    double thickness =
        std::max(12.0, diameter * 0.15);

    // Background ring

    QPen ringPen(gridColor());

    ringPen.setWidthF(thickness);

    painter.setPen(ringPen);

    painter.setBrush(Qt::NoBrush);

    painter.drawEllipse(circle);

    // Draw each status segment

    int startAngle = 90 * 16;

    int remainingAngle = 360 * 16;

    int lastNonZero = -1;

    for (int i = 0;
         i < chartValues.size(); i++)
    {
        if (chartValues[i] > 0)
            lastNonZero = i;
    }

    for (int i = 0;
         i < chartValues.size(); i++)
    {
        if (chartValues[i] == 0)
            continue;

        int spanAngle;

        if (i == lastNonZero)
        {
            spanAngle = remainingAngle;
        }
        else
        {
            spanAngle =
                static_cast<int>(
                    360.0 * 16
                    * chartValues[i]
                    / total);
        }

        QPen segmentPen(chartColors[i]);

        segmentPen.setWidthF(thickness);

        segmentPen.setCapStyle(
            Qt::FlatCap);

        painter.setPen(segmentPen);

        painter.drawArc(
            circle,
            startAngle,
            -spanAngle);

        startAngle -= spanAngle;

        remainingAngle -= spanAngle;
    }

    // Total inside donut

    QFont totalFont("Segoe UI", 22);

    totalFont.setBold(true);

    painter.setFont(totalFont);

    painter.setPen(textColor());

    painter.drawText(
        QRectF(
            centerX - diameter / 2,
            centerY - 24,
            diameter,
            35),
        Qt::AlignCenter,
        QString::number(total));

    painter.setFont(
        QFont("Segoe UI", 9));

    painter.setPen(
        secondaryTextColor());

    painter.drawText(
        QRectF(
            centerX - diameter / 2,
            centerY + 12,
            diameter,
            20),
        Qt::AlignCenter,
        "Total Patients");

    // Chart legend

    painter.setFont(
        QFont("Segoe UI", 9));

    int count = chartLabels.size();

    for (int i = 0; i < count; i++)
    {
        double legendX;

        double legendY;

        double legendWidth;

        if (wideLayout)
        {
            legendX =
                area.left() + diameter + 30;

            legendY =
                area.center().y()
                - count * 28 / 2.0
                + i * 28;

            legendWidth =
                area.right() - legendX;
        }
        else
        {
            int column = i % 2;

            int row = i / 2;

            legendWidth =
                area.width() / 2;

            legendX =
                area.left()
                + column * legendWidth;

            legendY =
                circle.bottom()
                + thickness / 2
                + 16
                + row * 24;
        }

        painter.setPen(Qt::NoPen);

        painter.setBrush(chartColors[i]);

        painter.drawRoundedRect(
            QRectF(
                legendX,
                legendY + 4,
                10,
                10),
            3, 3);

        painter.setPen(
            secondaryTextColor());

        QString legendText =
            chartLabels[i]
            + ": "
            + QString::number(
                chartValues[i]);

        QFontMetrics metrics(
            painter.font());

        legendText = metrics.elidedText(
            legendText,
            Qt::ElideRight,
            std::max(
                0,
                static_cast<int>(
                    legendWidth - 18)));

        painter.drawText(
            QRectF(
                legendX + 16,
                legendY,
                legendWidth - 16,
                20),
            Qt::AlignLeft |
                Qt::AlignVCenter,
            legendText);
    }
}

// Empty chart state

void ChartWidget::drawEmptyState(
    QPainter& painter,
    const QRectF& area)
{
    QPointF center = area.center();

    painter.setPen(
        QPen(gridColor(), 3));

    painter.setBrush(Qt::NoBrush);

    painter.drawEllipse(
        QPointF(
            center.x(),
            center.y() - 30),
        27, 27);

    painter.drawLine(
        QPointF(
            center.x() - 12,
            center.y() - 30),
        QPointF(
            center.x() + 12,
            center.y() - 30));

    QFont emptyFont("Segoe UI", 11);

    emptyFont.setBold(true);

    painter.setFont(emptyFont);

    painter.setPen(textColor());

    painter.drawText(
        QRectF(
            area.left(),
            center.y() + 8,
            area.width(),
            25),
        Qt::AlignCenter,
        "No patient data yet");

    painter.setFont(
        QFont("Segoe UI", 9));

    painter.setPen(
        secondaryTextColor());

    painter.drawText(
        QRectF(
            area.left(),
            center.y() + 35,
            area.width(),
            25),
        Qt::AlignCenter,
        "Register patients to view statistics");
}
