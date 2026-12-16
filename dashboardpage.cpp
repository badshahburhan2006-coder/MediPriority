
#include "dashboardpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QSizePolicy>
#include <QTableWidgetItem>
#include <QBrush>
#include <QFont>

// Constructor

DashboardPage::DashboardPage(
    PatientManager *manager,
    QWidget *parent)
    : QWidget(parent),
    patientManager(manager),
    darkMode(false)
{
    setupUI();

    refreshData();
}

// Main Dashboard Layout

void DashboardPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *rootLayout =
        new QVBoxLayout(this);

    rootLayout->setContentsMargins(0, 0, 0, 0);

    rootLayout->setSpacing(0);

    // Scrollable Dashboard

    QScrollArea *scrollArea =
        new QScrollArea();

    scrollArea->setWidgetResizable(true);

    scrollArea->setFrameShape(QFrame::NoFrame);

    scrollArea->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff);

    QWidget *content = new QWidget();

    content->setObjectName("pageContainer");

    QVBoxLayout *contentLayout =
        new QVBoxLayout(content);

    contentLayout->setContentsMargins(
        24, 24, 24, 24);

    contentLayout->setSpacing(20);

    // Dashboard Sections

    contentLayout->addWidget(
        createOverviewHeader());

    contentLayout->addWidget(
        createStatisticsSection());

    contentLayout->addWidget(
        createChartsSection());

    contentLayout->addWidget(
        createEmergencySection());

    contentLayout->addStretch();

    scrollArea->setWidget(content);

    rootLayout->addWidget(scrollArea);
}

// Overview Header

QWidget* DashboardPage::createOverviewHeader()
{
    QWidget *header = new QWidget();

    QHBoxLayout *layout =
        new QHBoxLayout(header);

    layout->setContentsMargins(0, 0, 0, 0);

    QVBoxLayout *titleLayout =
        new QVBoxLayout();

    titleLayout->setSpacing(4);

    QLabel *title =
        new QLabel("Patient Overview");

    title->setObjectName("sectionTitle");

    QLabel *subtitle =
        new QLabel(
            "Monitor patient activity and emergency operations");

    subtitle->setObjectName("secondaryText");

    subtitle->setWordWrap(true);

    titleLayout->addWidget(title);

    titleLayout->addWidget(subtitle);

    layout->addLayout(titleLayout, 1);

    addPatientButton =
        new QPushButton("+ Add Patient");

    addPatientButton->setCursor(
        Qt::PointingHandCursor);

    layout->addWidget(addPatientButton);

    connect(
        addPatientButton,
        &QPushButton::clicked,
        this,
        &DashboardPage::addPatientRequested);

    return header;
}

// Create Individual Statistics Card

QFrame* DashboardPage::createStatCard(
    const QString& title,
    const QString& description,
    const QColor& color,
    QLabel *&valueLabel)
{
    QFrame *card = new QFrame();

    card->setObjectName("statCard");

    card->setMinimumHeight(132);

    card->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Preferred);

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        16, 14, 16, 14);

    layout->setSpacing(8);

    // Colored Indicator

    QFrame *indicator = new QFrame();

    indicator->setFixedSize(36, 5);

    indicator->setStyleSheet(
        QString(
            "background-color: %1;"
            "border: none;"
            "border-radius: 2px;")
            .arg(color.name()));

    layout->addWidget(indicator);

    // Card Title

    QLabel *titleLabel =
        new QLabel(title);

    titleLabel->setObjectName("statTitle");

    titleLabel->setWordWrap(true);

    layout->addWidget(titleLabel);

    // Statistics Value

    valueLabel = new QLabel("0");

    valueLabel->setObjectName("statValue");

    valueLabel->setStyleSheet(
        QString("color: %1;")
            .arg(color.name()));

    layout->addWidget(valueLabel);

    // Card Description

    QLabel *descriptionLabel =
        new QLabel(description);

    descriptionLabel->setObjectName(
        "statDescription");

    descriptionLabel->setWordWrap(true);

    layout->addWidget(descriptionLabel);

    layout->addStretch();

    return card;
}

// Six Statistics Cards

QWidget* DashboardPage::createStatisticsSection()
{
    QWidget *section = new QWidget();

    QGridLayout *layout =
        new QGridLayout(section);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->setHorizontalSpacing(16);

    layout->setVerticalSpacing(16);

    // Total Patients

    layout->addWidget(
        createStatCard(
            "Total Patients",
            "All registered patients",
            QColor("#3b82f6"),
            totalPatientsLabel),
        0, 0);

    // Emergency Patients

    layout->addWidget(
        createStatCard(
            "Emergency",
            "Emergency priority queue",
            QColor("#ef4444"),
            emergencyPatientsLabel),
        0, 1);

    // Normal Waiting

    layout->addWidget(
        createStatCard(
            "Normal Waiting",
            "First In, First Out queue",
            QColor("#d97706"),
            normalWaitingLabel),
        0, 2);

    // Under Treatment

    layout->addWidget(
        createStatCard(
            "Under Treatment",
            "Currently receiving treatment",
            QColor("#0891b2"),
            underTreatmentLabel),
        1, 0);

    // Completed Patients

    layout->addWidget(
        createStatCard(
            "Completed",
            "Treatment completed",
            QColor("#16a34a"),
            completedPatientsLabel),
        1, 1);

    // Critical Patients

    layout->addWidget(
        createStatCard(
            "Critical Waiting",
            "Highest priority patients",
            QColor("#dc2626"),
            criticalPatientsLabel),
        1, 2);

    for (int column = 0; column < 3; column++)
    {
        layout->setColumnStretch(column, 1);
    }

    return section;
}

// Charts Section

QWidget* DashboardPage::createChartsSection()
{
    QWidget *section = new QWidget();

    QVBoxLayout *layout =
        new QVBoxLayout(section);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->setSpacing(12);

    QLabel *title =
        new QLabel("Patient Analytics");

    title->setObjectName("sectionTitle");

    layout->addWidget(title);

    QHBoxLayout *chartsLayout =
        new QHBoxLayout();

    chartsLayout->setSpacing(16);

    // Priority Bar Chart

    priorityChart = new ChartWidget();

    priorityChart->setChartType(
        ChartWidget::BarChart);

    priorityChart->setTitle(
        "Priority Distribution");

    priorityChart->setMinimumHeight(320);

    chartsLayout->addWidget(
        priorityChart, 1);

    // Patient Status Donut Chart

    statusChart = new ChartWidget();

    statusChart->setChartType(
        ChartWidget::DonutChart);

    statusChart->setTitle(
        "Patient Status");

    statusChart->setMinimumHeight(320);

    chartsLayout->addWidget(
        statusChart, 1);

    layout->addLayout(chartsLayout);

    return section;
}

// Emergency Queue Section

QWidget* DashboardPage::createEmergencySection()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        18, 18, 18, 18);

    layout->setSpacing(14);

    // Section Header

    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QVBoxLayout *titleLayout =
        new QVBoxLayout();

    QLabel *title =
        new QLabel("Emergency Queue");

    title->setObjectName("sectionTitle");

    QLabel *subtitle =
        new QLabel(
            "Patients ordered by Max Heap priority");

    subtitle->setObjectName("secondaryText");

    subtitle->setWordWrap(true);

    titleLayout->addWidget(title);

    titleLayout->addWidget(subtitle);

    headerLayout->addLayout(titleLayout, 1);

    // View Emergency Button

    viewEmergencyButton =
        new QPushButton("View All");

    viewEmergencyButton->setObjectName(
        "secondaryButton");

    viewEmergencyButton->setCursor(
        Qt::PointingHandCursor);

    headerLayout->addWidget(
        viewEmergencyButton);

    // Call Next Button

    callNextButton =
        new QPushButton("Call Next");

    callNextButton->setObjectName(
        "dangerButton");

    callNextButton->setCursor(
        Qt::PointingHandCursor);

    headerLayout->addWidget(
        callNextButton);

    layout->addLayout(headerLayout);

    // Emergency Table

    emergencyTable = new QTableWidget();

    emergencyTable->setColumnCount(5);

    emergencyTable->setHorizontalHeaderLabels(
        {
            "Patient ID",
            "Patient Name",
            "Age",
            "Priority",
            "Status"
        });

    emergencyTable->verticalHeader()->hide();

    emergencyTable->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::Stretch);

    emergencyTable->horizontalHeader()
        ->setSectionResizeMode(
            0, QHeaderView::ResizeToContents);

    emergencyTable->horizontalHeader()
        ->setSectionResizeMode(
            2, QHeaderView::ResizeToContents);

    emergencyTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    emergencyTable->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    emergencyTable->setSelectionMode(
        QAbstractItemView::SingleSelection);

    emergencyTable->setAlternatingRowColors(
        true);

    emergencyTable->setShowGrid(false);

    emergencyTable->verticalHeader()
        ->setDefaultSectionSize(42);

    emergencyTable->setMinimumHeight(230);

    emergencyTable->setSortingEnabled(false);

    layout->addWidget(emergencyTable);

    // Empty Queue Message

    emptyQueueLabel =
        new QLabel(
            "No emergency patients waiting");

    emptyQueueLabel->setObjectName(
        "secondaryText");

    emptyQueueLabel->setAlignment(
        Qt::AlignCenter);

    emptyQueueLabel->setMinimumHeight(65);

    layout->addWidget(emptyQueueLabel);

    // Button Connections

    connect(
        viewEmergencyButton,
        &QPushButton::clicked,
        this,
        &DashboardPage::emergencyPageRequested);

    connect(
        callNextButton,
        &QPushButton::clicked,
        this,
        &DashboardPage::callNextRequested);

    return card;
}

// Refresh Entire Dashboard

void DashboardPage::refreshData()
{
    if (patientManager == nullptr)
    {
        return;
    }

    refreshStatistics();

    refreshCharts();

    refreshEmergencyTable();
}

// Refresh Statistics Cards

void DashboardPage::refreshStatistics()
{
    DashboardStats stats =
        patientManager->getStats();

    totalPatientsLabel->setText(
        QString::number(stats.totalPatients));

    emergencyPatientsLabel->setText(
        QString::number(stats.emergencyPatients));

    normalWaitingLabel->setText(
        QString::number(stats.normalWaiting));

    underTreatmentLabel->setText(
        QString::number(stats.underTreatment));

    completedPatientsLabel->setText(
        QString::number(stats.completedPatients));

    criticalPatientsLabel->setText(
        QString::number(stats.criticalPatients));
}

// Refresh Charts from Backend

void DashboardPage::refreshCharts()
{
    DashboardStats stats =
        patientManager->getStats();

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
            QColor("#22c55e"),
            QColor("#3b82f6"),
            QColor("#eab308"),
            QColor("#f97316"),
            QColor("#ef4444")
        });

    statusChart->setData(
        {
            "Emergency",
            "Normal Waiting",
            "Under Treatment",
            "Completed"
        },
        {
            stats.emergencyPatients,
            stats.normalWaiting,
            stats.underTreatment,
            stats.completedPatients
        },
        {
            QColor("#ef4444"),
            QColor("#3b82f6"),
            QColor("#f59e0b"),
            QColor("#22c55e")
        });
}

// Refresh Emergency Table

void DashboardPage::refreshEmergencyTable()
{
    std::vector<Patient> patients =
        patientManager->getEmergencyPatients();

    int total =
        static_cast<int>(patients.size());

    // Show First Five Emergency Patients

    int visibleRows = total;

    if (visibleRows > 5)
    {
        visibleRows = 5;
    }

    emergencyTable->clearContents();

    emergencyTable->setRowCount(visibleRows);

    for (int row = 0; row < visibleRows; row++)
    {
        const Patient& patient = patients[row];

        QTableWidgetItem *idItem =
            new QTableWidgetItem(
                QString::number(patient.id));

        QTableWidgetItem *nameItem =
            new QTableWidgetItem(
                QString::fromStdString(
                    patient.name));

        QTableWidgetItem *ageItem =
            new QTableWidgetItem(
                QString::number(patient.age));

        QTableWidgetItem *priorityItem =
            new QTableWidgetItem(
                getPriorityName(patient.priority));

        QTableWidgetItem *statusItem =
            new QTableWidgetItem(
                QString::fromStdString(
                    patient.status));

        idItem->setTextAlignment(
            Qt::AlignCenter);

        ageItem->setTextAlignment(
            Qt::AlignCenter);

        priorityItem->setForeground(
            QBrush(
                getPriorityColor(
                    patient.priority)));

        QFont priorityFont =
            priorityItem->font();

        priorityFont.setBold(true);

        priorityItem->setFont(priorityFont);

        emergencyTable->setItem(
            row, 0, idItem);

        emergencyTable->setItem(
            row, 1, nameItem);

        emergencyTable->setItem(
            row, 2, ageItem);

        emergencyTable->setItem(
            row, 3, priorityItem);

        emergencyTable->setItem(
            row, 4, statusItem);
    }

    emptyQueueLabel->setVisible(total == 0);

    callNextButton->setEnabled(total > 0);
}

// Priority Names

QString DashboardPage::getPriorityName(
    int priority) const
{
    switch (priority)
    {
    case 1:
        return "P1 - Normal";

    case 2:
        return "P2 - Mild";

    case 3:
        return "P3 - Moderate";

    case 4:
        return "P4 - Severe";

    case 5:
        return "P5 - Critical";

    default:
        return "Unknown";
    }
}

// Priority Colors

QColor DashboardPage::getPriorityColor(
    int priority) const
{
    switch (priority)
    {
    case 1:
        return QColor("#16a34a");

    case 2:
        return QColor("#3b82f6");

    case 3:
        return QColor("#d97706");

    case 4:
        return QColor("#f97316");

    case 5:
        return QColor("#ef4444");

    default:
        return QColor("#64748b");
    }
}

// Dark Mode Support

void DashboardPage::setDarkMode(bool enabled)
{
    darkMode = enabled;

    priorityChart->setDarkMode(darkMode);

    statusChart->setDarkMode(darkMode);

    refreshEmergencyTable();
}
