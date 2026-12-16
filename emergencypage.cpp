
#include "emergencypage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QTableWidgetItem>
#include <QColor>
#include <QBrush>
#include <QFont>

EmergencyPage::EmergencyPage(
    PatientManager *manager,
    QWidget *parent)
    : EmergencyPage(manager, true, parent)
{
}

EmergencyPage::EmergencyPage(
    PatientManager *manager,
    bool emergencyMode,
    QWidget *parent)
    : QWidget(parent),
    patientManager(manager),
    emergencyMode(emergencyMode)
{
    setupUI();

    refreshData();
}

// Create page layout

void EmergencyPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *rootLayout =
        new QVBoxLayout(this);

    rootLayout->setContentsMargins(
        0, 0, 0, 0);

    QScrollArea *scrollArea =
        new QScrollArea();

    scrollArea->setWidgetResizable(true);

    scrollArea->setFrameShape(
        QFrame::NoFrame);

    QWidget *content = new QWidget();

    content->setObjectName("pageContainer");

    QVBoxLayout *layout =
        new QVBoxLayout(content);

    layout->setContentsMargins(
        24, 24, 24, 24);

    layout->setSpacing(18);

    // Header

    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QVBoxLayout *titleLayout =
        new QVBoxLayout();

    QLabel *title = new QLabel(
        emergencyMode
            ? "Emergency Management"
            : "Normal Waiting Queue");

    title->setObjectName("sectionTitle");

    QLabel *subtitle = new QLabel(
        emergencyMode
            ? "Max Heap priority scheduling"
            : "First In, First Out scheduling");

    subtitle->setObjectName("secondaryText");

    titleLayout->addWidget(title);

    titleLayout->addWidget(subtitle);

    headerLayout->addLayout(titleLayout, 1);

    QPushButton *addButton =
        new QPushButton("+ Add Patient");

    headerLayout->addWidget(addButton);

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &EmergencyPage::addPatientRequested);

    layout->addLayout(headerLayout);

    // Statistics cards

    QGridLayout *statsLayout =
        new QGridLayout();

    statsLayout->setSpacing(14);

    auto createStatCard =
        [](const QString& title,
           const QString& color,
           QLabel *&valueLabel)
    {
        QFrame *card = new QFrame();

        card->setObjectName("statCard");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(
            18, 16, 18, 16);

        QLabel *label = new QLabel(title);

        label->setObjectName("statTitle");

        label->setWordWrap(true);

        valueLabel = new QLabel("0");

        valueLabel->setObjectName("statValue");

        valueLabel->setStyleSheet(
            QString("color: %1;").arg(color));

        cardLayout->addWidget(label);

        cardLayout->addWidget(valueLabel);

        return card;
    };

    statsLayout->addWidget(
        createStatCard(
            emergencyMode
                ? "Emergency Waiting"
                : "Normal Waiting",
            emergencyMode
                ? "#dc2626"
                : "#2563eb",
            waitingCountLabel),
        0, 0);

    statsLayout->addWidget(
        createStatCard(
            emergencyMode
                ? "Critical Waiting"
                : "Under Treatment (P1-P2)",
            emergencyMode
                ? "#ef4444"
                : "#0891b2",
            criticalCountLabel),
        0, 1);

    QFrame *algorithmCard = new QFrame();

    algorithmCard->setObjectName("statCard");

    QVBoxLayout *algorithmLayout =
        new QVBoxLayout(algorithmCard);

    QLabel *algorithmTitle =
        new QLabel("Data Structure");

    algorithmTitle->setObjectName("statTitle");

    QLabel *algorithmName = new QLabel(
        emergencyMode ? "Max Heap" : "FIFO Queue");

    algorithmName->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: #0d9488;");

    algorithmName->setWordWrap(true);

    algorithmLayout->addWidget(algorithmTitle);

    algorithmLayout->addWidget(algorithmName);

    statsLayout->addWidget(algorithmCard, 0, 2);

    for (int i = 0; i < 3; i++)
    {
        statsLayout->setColumnStretch(i, 1);
    }

    layout->addLayout(statsLayout);

    // Next patient card

    QFrame *nextCard = new QFrame();

    nextCard->setObjectName("card");

    QVBoxLayout *nextLayout =
        new QVBoxLayout(nextCard);

    nextLayout->setContentsMargins(
        20, 20, 20, 20);

    QLabel *nextTitle =
        new QLabel("Next Patient");

    nextTitle->setObjectName("sectionTitle");

    nextLayout->addWidget(nextTitle);

    nextPatientLabel =
        new QLabel("No patients waiting");

    nextPatientLabel->setTextFormat(
        Qt::PlainText);

    nextPatientLabel->setWordWrap(true);

    nextPatientLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "padding: 10px;");

    nextLayout->addWidget(nextPatientLabel);

    QLabel *rule = new QLabel(
        emergencyMode
            ? "Highest priority first. Earlier arrival breaks ties."
            : "The earliest arriving patient is called first.");

    rule->setObjectName("secondaryText");

    rule->setWordWrap(true);

    nextLayout->addWidget(rule);

    QHBoxLayout *actionLayout =
        new QHBoxLayout();

    callNextButton = new QPushButton(
        emergencyMode
            ? "Call Next Emergency"
            : "Call Next Normal Patient");

    if (emergencyMode)
    {
        callNextButton->setObjectName(
            "dangerButton");
    }

    callNextButton->setMinimumHeight(42);

    QPushButton *recordsButton =
        new QPushButton("Patient Records");

    recordsButton->setObjectName(
        "secondaryButton");

    actionLayout->addWidget(
        callNextButton, 1);

    actionLayout->addWidget(recordsButton);

    nextLayout->addLayout(actionLayout);

    layout->addWidget(nextCard);

    connect(
        callNextButton,
        &QPushButton::clicked,
        this,
        &EmergencyPage::callNextPatient);

    connect(
        recordsButton,
        &QPushButton::clicked,
        this,
        &EmergencyPage::patientRecordsRequested);

    // Queue table

    QFrame *tableCard = new QFrame();

    tableCard->setObjectName("card");

    QVBoxLayout *tableLayout =
        new QVBoxLayout(tableCard);

    tableLayout->setContentsMargins(
        18, 18, 18, 18);

    QLabel *tableTitle = new QLabel(
        emergencyMode
            ? "Emergency Priority Order"
            : "Patient Waiting Order");

    tableTitle->setObjectName("sectionTitle");

    tableLayout->addWidget(tableTitle);

    queueTable = new QTableWidget();

    queueTable->setColumnCount(7);

    queueTable->setHorizontalHeaderLabels({
        "Position",
        "Patient ID",
        "Name",
        "Age",
        "Condition",
        "Priority",
        "Arrival"
    });

    queueTable->verticalHeader()->hide();

    queueTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    queueTable->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    queueTable->setAlternatingRowColors(true);

    queueTable->setSortingEnabled(false);

    queueTable->setShowGrid(false);

    queueTable->setWordWrap(false);

    queueTable->setMinimumHeight(300);

    queueTable->verticalHeader()
        ->setDefaultSectionSize(44);

    queueTable->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::Interactive);

    queueTable->setColumnWidth(0, 80);
    queueTable->setColumnWidth(1, 90);
    queueTable->setColumnWidth(2, 150);
    queueTable->setColumnWidth(3, 60);
    queueTable->setColumnWidth(4, 160);
    queueTable->setColumnWidth(5, 130);
    queueTable->setColumnWidth(6, 85);

    queueTable->horizontalHeader()
        ->setStretchLastSection(true);

    tableLayout->addWidget(queueTable);

    emptyLabel = new QLabel(
        "No patients in this queue.");

    emptyLabel->setObjectName(
        "secondaryText");

    emptyLabel->setAlignment(
        Qt::AlignCenter);

    emptyLabel->setMinimumHeight(50);

    tableLayout->addWidget(emptyLabel);

    layout->addWidget(tableCard);

    messageLabel = new QLabel();

    messageLabel->setTextFormat(
        Qt::PlainText);

    messageLabel->setWordWrap(true);

    messageLabel->hide();

    layout->addWidget(messageLabel);

    layout->addStretch();

    scrollArea->setWidget(content);

    rootLayout->addWidget(scrollArea);
}

// Refresh live queue data

void EmergencyPage::refreshData()
{
    if (!patientManager)
        return;

    DashboardStats stats =
        patientManager->getStats();

    std::vector<Patient> patients =
        emergencyMode
            ? patientManager->getEmergencyPatients()
            : patientManager->getWaitingPatients();

    waitingCountLabel->setText(
        QString::number(patients.size()));

    int secondaryCount = 0;

    if (emergencyMode)
    {
        secondaryCount =
            stats.criticalPatients;
    }
    else
    {
        for (const Patient& patient :
             patientManager->getAllPatients())
        {
            if (patient.priority <= 2 &&
                patient.status == "Under Treatment")
            {
                secondaryCount++;
            }
        }
    }

    criticalCountLabel->setText(
        QString::number(secondaryCount));

    queueTable->clearContents();

    queueTable->setRowCount(
        static_cast<int>(patients.size()));

    for (int row = 0;
         row < static_cast<int>(patients.size());
         row++)
    {
        const Patient& patient = patients[row];

        queueTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::number(row + 1)));

        queueTable->setItem(
            row, 1,
            new QTableWidgetItem(
                QString::number(patient.id)));

        queueTable->setItem(
            row, 2,
            new QTableWidgetItem(
                QString::fromStdString(patient.name)));

        queueTable->setItem(
            row, 3,
            new QTableWidgetItem(
                QString::number(patient.age)));

        queueTable->setItem(
            row, 4,
            new QTableWidgetItem(
                QString::fromStdString(patient.disease)));

        QTableWidgetItem *priorityItem =
            new QTableWidgetItem(
                priorityName(patient.priority));

        priorityItem->setForeground(
            QBrush(QColor(
                priorityColor(patient.priority))));

        QFont font = priorityItem->font();

        font.setBold(true);

        priorityItem->setFont(font);

        queueTable->setItem(
            row, 5, priorityItem);

        queueTable->setItem(
            row, 6,
            new QTableWidgetItem(
                QString::number(patient.arrivalOrder)));

        for (int column : {0, 1, 3, 6})
        {
            queueTable->item(row, column)
            ->setTextAlignment(Qt::AlignCenter);
        }
    }

    if (patients.empty())
    {
        nextPatientLabel->setText(
            "No patients waiting");
    }
    else
    {
        const Patient& next = patients.front();

        nextPatientLabel->setText(
            QString("#%1 - %2 | Age: %3 | %4")
                .arg(next.id)
                .arg(QString::fromStdString(next.name))
                .arg(next.age)
                .arg(priorityName(next.priority)));
    }

    emptyLabel->setVisible(patients.empty());

    callNextButton->setEnabled(!patients.empty());
}

// Call the next patient

void EmergencyPage::callNextPatient()
{
    if (!patientManager)
        return;

    auto patients =
        emergencyMode
            ? patientManager->getEmergencyPatients()
            : patientManager->getWaitingPatients();

    if (patients.empty())
    {
        showMessage("No patients waiting.", false);
        return;
    }

    Patient next = patients.front();

    bool success =
        emergencyMode
            ? patientManager->callNextEmergency()
            : patientManager->callNextNormal();

    if (!success)
    {
        showMessage(
            QString::fromStdString(
                patientManager->getLastError()),
            false);

        return;
    }

    refreshData();

    showMessage(
        QString("Patient #%1 (%2) is now Under Treatment.")
            .arg(next.id)
            .arg(QString::fromStdString(next.name)),
        true);

    emit recordsChanged();
}

// Priority labels

QString EmergencyPage::priorityName(int priority) const
{
    switch (priority)
    {
    case 1: return "P1 - Normal";
    case 2: return "P2 - Mild";
    case 3: return "P3 - Moderate";
    case 4: return "P4 - Severe";
    case 5: return "P5 - Critical";
    default: return "Unknown";
    }
}

QString EmergencyPage::priorityColor(int priority) const
{
    switch (priority)
    {
    case 1: return "#16a34a";
    case 2: return "#3b82f6";
    case 3: return "#d97706";
    case 4: return "#ea580c";
    case 5: return "#dc2626";
    default: return "#64748b";
    }
}

// Feedback message

void EmergencyPage::showMessage(
    const QString& message,
    bool success)
{
    messageLabel->setText(message);

    messageLabel->setStyleSheet(
        success
            ? "background-color: #dcfce7;"
              "color: #166534;"
              "padding: 14px;"
              "border-radius: 8px;"
            : "background-color: #fee2e2;"
              "color: #991b1b;"
              "padding: 14px;"
              "border-radius: 8px;");

    messageLabel->show();
}
