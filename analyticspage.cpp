#include "analyticspage.h"
#include "chartwidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QScrollArea>
#include <QColor>
#include <QStringList>
#include <QVector>

AnalyticsPage::AnalyticsPage(
    PatientManager *manager,
    QWidget *parent
    )
    : QWidget(parent),
    patientManager(manager)
{
    setupUI();
    refreshData();
}

void AnalyticsPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    scroll->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    QWidget *content = new QWidget;
    content->setObjectName("pageContainer");

    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    QLabel *heading = new QLabel(
        "Patient Analytics"
        );

    heading->setObjectName("sectionTitle");

    layout->addWidget(heading);

    QHBoxLayout *stats = new QHBoxLayout;
    stats->setSpacing(12);

    auto createStat = [&](const QString &title,
                          QLabel *&value)
    {
        QFrame *card = new QFrame;
        card->setObjectName("statCard");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(
            18, 18, 18, 18
            );

        QLabel *label = new QLabel(title);
        label->setObjectName("statTitle");
        label->setWordWrap(true);

        value = new QLabel("0");
        value->setObjectName("statValue");

        cardLayout->addWidget(label);
        cardLayout->addWidget(value);

        stats->addWidget(card, 1);
    };

    createStat("Total Patients", totalLabel);

    createStat(
        "Completion Rate",
        completionLabel
        );

    createStat(
        "Average Age",
        averageAgeLabel
        );

    layout->addLayout(stats);

    QGridLayout *charts = new QGridLayout;
    charts->setSpacing(16);

    auto createChart =
        [&](const QString &title,
            ChartWidget::ChartType type,
            int row,
            int column)
    {
        QFrame *card = new QFrame;
        card->setObjectName("card");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(
            12, 12, 12, 12
            );

        ChartWidget *chart = new ChartWidget(card);

        chart->setTitle(title);
        chart->setChartType(type);
        chart->setMinimumHeight(260);

        cardLayout->addWidget(chart);

        charts->addWidget(card, row, column);

        return chart;
    };

    priorityChart = createChart(
        "Priority Distribution",
        ChartWidget::BarChart,
        0, 0
        );

    statusChart = createChart(
        "Patient Status",
        ChartWidget::DonutChart,
        0, 1
        );

    ageChart = createChart(
        "Age Distribution",
        ChartWidget::BarChart,
        1, 0
        );

    genderChart = createChart(
        "Gender Distribution",
        ChartWidget::DonutChart,
        1, 1
        );

    charts->setColumnStretch(0, 1);
    charts->setColumnStretch(1, 1);

    layout->addLayout(charts);

    QLabel *note = new QLabel(
        "Statistics are based on all currently "
        "registered patient records."
        );

    note->setObjectName("secondaryText");
    note->setWordWrap(true);

    layout->addWidget(note);
    layout->addStretch();

    scroll->setWidget(content);
    root->addWidget(scroll);
}

void AnalyticsPage::refreshData()
{
    auto patients =
        patientManager->getAllPatients();

    auto stats =
        patientManager->getStats();

    int total = stats.totalPatients;

    double completionRate = total > 0
                                ? 100.0 * stats.completedPatients / total
                                : 0.0;

    double totalAge = 0;

    QVector<int> ages(4, 0);
    QVector<int> genders(3, 0);

    for (const Patient &patient : patients)
    {
        totalAge += patient.age;

        if (patient.age < 18)
            ages[0]++;
        else if (patient.age < 40)
            ages[1]++;
        else if (patient.age < 60)
            ages[2]++;
        else
            ages[3]++;

        QString gender =
            QString::fromStdString(
                patient.gender
                ).trimmed().toLower();

        if (gender == "male")
            genders[0]++;
        else if (gender == "female")
            genders[1]++;
        else
            genders[2]++;
    }

    totalLabel->setText(
        QString::number(total)
        );

    completionLabel->setText(
        QString::number(
            completionRate, 'f', 1
            ) + "%"
        );

    averageAgeLabel->setText(
        total > 0
            ? QString::number(
                  totalAge / total, 'f', 1
                  ) + " yrs"
            : QString("N/A")
        );

    priorityChart->setData(
        {"P1", "P2", "P3", "P4", "P5"},
        {
            stats.priorityCounts[0],
            stats.priorityCounts[1],
            stats.priorityCounts[2],
            stats.priorityCounts[3],
            stats.priorityCounts[4]
        },
        {
            QColor("#10B981"),
            QColor("#3B82F6"),
            QColor("#EAB308"),
            QColor("#F97316"),
            QColor("#EF4444")
        }
        );

    statusChart->setData(
        {
            "Waiting",
            "Under Treatment",
            "Completed"
        },
        {
            stats.emergencyPatients +
                stats.normalWaiting,
            stats.underTreatment,
            stats.completedPatients
        },
        {
            QColor("#F59E0B"),
            QColor("#3B82F6"),
            QColor("#10B981")
        }
        );

    ageChart->setData(
        {"0-17", "18-39", "40-59", "60+"},
        ages,
        {
            QColor("#14B8A6"),
            QColor("#3B82F6"),
            QColor("#8B5CF6"),
            QColor("#F97316")
        }
        );

    genderChart->setData(
        {"Male", "Female", "Other"},
        genders,
        {
            QColor("#3B82F6"),
            QColor("#EC4899"),
            QColor("#8B5CF6")
        }
        );
}

void AnalyticsPage::setDarkMode(bool enabled)
{
    priorityChart->setDarkMode(enabled);
    statusChart->setDarkMode(enabled);
    ageChart->setDarkMode(enabled);
    genderChart->setDarkMode(enabled);
}