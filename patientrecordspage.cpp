
#include "patientrecordspage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QTextEdit>
#include <QIntValidator>
#include <QColor>
#include <QBrush>
#include <QFont>
#include <QSignalBlocker>

#include <vector>

// Constructor

PatientRecordsPage::PatientRecordsPage(
    PatientManager *manager,
    QWidget *parent)
    : QWidget(parent),
    patientManager(manager)
{
    setupUI();

    refreshData();
}

// Main Page Layout

void PatientRecordsPage::setupUI()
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

    content->setObjectName(
        "pageContainer");

    QVBoxLayout *contentLayout =
        new QVBoxLayout(content);

    contentLayout->setContentsMargins(
        24, 24, 24, 24);

    contentLayout->setSpacing(18);

    contentLayout->addWidget(
        createHeader());

    contentLayout->addWidget(
        createFilterSection());

    contentLayout->addWidget(
        createTableSection(), 1);

    contentLayout->addWidget(
        createActionSection());

    messageLabel = new QLabel();

    messageLabel->setWordWrap(true);

    messageLabel->setTextFormat(
        Qt::PlainText);

    messageLabel->hide();

    contentLayout->addWidget(
        messageLabel);

    scrollArea->setWidget(content);

    rootLayout->addWidget(scrollArea);

    // Search Connections

    connect(
        searchButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::refreshData);

    connect(
        searchInput,
        &QLineEdit::returnPressed,
        this,
        &PatientRecordsPage::refreshData);

    connect(
        resetButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::resetFilters);

    // Filter Connections

    connect(
        statusFilter,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refreshData();
        });

    connect(
        sortFilter,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refreshData();
        });

    connect(
        sortOrder,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refreshData();
        });

    // Table Selection

    connect(
        patientTable,
        &QTableWidget::itemSelectionChanged,
        this,
        &PatientRecordsPage::updateActionButtons);

    connect(
        patientTable,
        &QTableWidget::cellDoubleClicked,
        this,
        [this](int, int)
        {
            viewPatient();
        });

    // Action Connections

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::addPatientRequested);

    connect(
        viewButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::viewPatient);

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::editPatient);

    connect(
        deleteButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::deletePatient);

    connect(
        completeButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::completeTreatment);

    connect(
        undoButton,
        &QPushButton::clicked,
        this,
        &PatientRecordsPage::undoAction);
}

// Page Header

QWidget* PatientRecordsPage::createHeader()
{
    QWidget *section = new QWidget();

    QHBoxLayout *layout =
        new QHBoxLayout(section);

    layout->setContentsMargins(
        0, 0, 0, 0);

    QVBoxLayout *titleLayout =
        new QVBoxLayout();

    QLabel *title =
        new QLabel("Patient Records");

    title->setObjectName(
        "sectionTitle");

    QLabel *subtitle =
        new QLabel(
            "Search, update and manage all registered patients.");

    subtitle->setObjectName(
        "secondaryText");

    subtitle->setWordWrap(true);

    titleLayout->addWidget(title);

    titleLayout->addWidget(subtitle);

    layout->addLayout(titleLayout, 1);

    addButton =
        new QPushButton("+ Add Patient");

    addButton->setCursor(
        Qt::PointingHandCursor);

    layout->addWidget(addButton);

    return section;
}

// Search and Filters

QWidget* PatientRecordsPage::createFilterSection()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        18, 18, 18, 18);

    layout->setSpacing(14);

    QLabel *title =
        new QLabel("Search and Filters");

    title->setObjectName(
        "sectionTitle");

    layout->addWidget(title);

    // Search Row

    QHBoxLayout *searchLayout =
        new QHBoxLayout();

    searchInput = new QLineEdit();

    searchInput->setPlaceholderText(
        "Search by patient ID or name...");

    searchInput->setMinimumHeight(40);

    searchButton =
        new QPushButton("Search");

    resetButton =
        new QPushButton("Reset");

    resetButton->setObjectName(
        "secondaryButton");

    searchLayout->addWidget(
        searchInput, 1);

    searchLayout->addWidget(
        searchButton);

    searchLayout->addWidget(
        resetButton);

    layout->addLayout(searchLayout);

    // Filters

    QGridLayout *filterLayout =
        new QGridLayout();

    filterLayout->setSpacing(12);

    QLabel *statusLabel =
        new QLabel("Patient Status");

    statusLabel->setObjectName(
        "formLabel");

    filterLayout->addWidget(
        statusLabel, 0, 0);

    statusFilter = new QComboBox();

    statusFilter->addItems({
        "All Statuses",
        "Waiting",
        "Under Treatment",
        "Completed",
        "Emergency Waiting",
        "Normal Waiting"
    });

    statusFilter->setMinimumHeight(40);

    filterLayout->addWidget(
        statusFilter, 1, 0);

    QLabel *sortLabel =
        new QLabel("Sort By");

    sortLabel->setObjectName(
        "formLabel");

    filterLayout->addWidget(
        sortLabel, 0, 1);

    sortFilter = new QComboBox();

    sortFilter->addItems({
        "Patient ID",
        "Patient Name",
        "Age",
        "Priority",
        "Arrival Order"
    });

    sortFilter->setMinimumHeight(40);

    filterLayout->addWidget(
        sortFilter, 1, 1);

    QLabel *orderLabel =
        new QLabel("Sort Order");

    orderLabel->setObjectName(
        "formLabel");

    filterLayout->addWidget(
        orderLabel, 0, 2);

    sortOrder = new QComboBox();

    sortOrder->addItems({
        "Ascending",
        "Descending"
    });

    sortOrder->setMinimumHeight(40);

    filterLayout->addWidget(
        sortOrder, 1, 2);

    filterLayout->setColumnStretch(0, 1);
    filterLayout->setColumnStretch(1, 1);
    filterLayout->setColumnStretch(2, 1);

    layout->addLayout(filterLayout);

    return card;
}

// Patient Table

QWidget* PatientRecordsPage::createTableSection()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        18, 18, 18, 18);

    layout->setSpacing(12);

    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QLabel *title =
        new QLabel("All Patient Records");

    title->setObjectName(
        "sectionTitle");

    recordCountLabel =
        new QLabel("0 patients");

    recordCountLabel->setObjectName(
        "secondaryText");

    headerLayout->addWidget(title);

    headerLayout->addStretch();

    headerLayout->addWidget(
        recordCountLabel);

    layout->addLayout(headerLayout);

    patientTable = new QTableWidget();

    patientTable->setColumnCount(7);

    patientTable->setHorizontalHeaderLabels({
        "Patient ID",
        "Patient Name",
        "Age",
        "Gender",
        "Condition",
        "Priority",
        "Status"
    });

    patientTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    patientTable->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    patientTable->setSelectionMode(
        QAbstractItemView::SingleSelection);

    patientTable->setAlternatingRowColors(true);

    patientTable->setShowGrid(false);

    patientTable->setSortingEnabled(false);

    patientTable->setWordWrap(false);

    patientTable->verticalHeader()->hide();

    patientTable->verticalHeader()
        ->setDefaultSectionSize(44);

    patientTable->setMinimumHeight(300);

    patientTable->horizontalHeader()
        ->setSectionResizeMode(
            QHeaderView::Interactive);

    patientTable->setColumnWidth(0, 95);
    patientTable->setColumnWidth(1, 150);
    patientTable->setColumnWidth(2, 65);
    patientTable->setColumnWidth(3, 100);
    patientTable->setColumnWidth(4, 180);
    patientTable->setColumnWidth(5, 145);
    patientTable->setColumnWidth(6, 145);

    patientTable->horizontalHeader()
        ->setStretchLastSection(true);

    layout->addWidget(patientTable, 1);

    QLabel *hint =
        new QLabel(
            "Select a patient to manage their record. "
            "Double-click a row to view details.");

    hint->setObjectName("secondaryText");

    hint->setWordWrap(true);

    layout->addWidget(hint);

    return card;
}

// Action Buttons

QWidget* PatientRecordsPage::createActionSection()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        18, 18, 18, 18);

    layout->setSpacing(12);

    QLabel *title =
        new QLabel("Patient Actions");

    title->setObjectName(
        "sectionTitle");

    layout->addWidget(title);

    QGridLayout *buttonsLayout =
        new QGridLayout();

    buttonsLayout->setSpacing(10);

    viewButton =
        new QPushButton("View Details");

    viewButton->setObjectName(
        "infoButton");

    editButton =
        new QPushButton("Edit Patient");

    completeButton =
        new QPushButton(
            "Complete Treatment");

    completeButton->setObjectName(
        "successButton");

    deleteButton =
        new QPushButton("Delete Patient");

    deleteButton->setObjectName(
        "dangerButton");

    undoButton =
        new QPushButton("Undo Last Action");

    undoButton->setObjectName(
        "warningButton");

    buttonsLayout->addWidget(
        viewButton, 0, 0);

    buttonsLayout->addWidget(
        editButton, 0, 1);

    buttonsLayout->addWidget(
        completeButton, 1, 0);

    buttonsLayout->addWidget(
        deleteButton, 1, 1);

    buttonsLayout->addWidget(
        undoButton, 2, 0, 1, 2);

    buttonsLayout->setColumnStretch(0, 1);
    buttonsLayout->setColumnStretch(1, 1);

    layout->addLayout(buttonsLayout);

    return card;
}

// Refresh Patient Records

void PatientRecordsPage::refreshData()
{
    if (patientManager == nullptr)
    {
        return;
    }

    // Remember Selected Patient

    int selectedId =
        getSelectedPatientId();

    QString query =
        searchInput->text().trimmed();

    std::vector<Patient> patients;

    bool numericSearch = false;

    int searchId =
        query.toInt(&numericSearch);

    // Hash Table Search

    if (!query.isEmpty() && numericSearch)
    {
        const Patient *patient =
            patientManager->searchPatient(
                searchId);

        if (patient != nullptr)
        {
            patients.push_back(*patient);
        }
    }
    else
    {
        // Merge Sort

        SortField field = SortField::ID;

        switch (sortFilter->currentIndex())
        {
        case 1:
            field = SortField::Name;
            break;

        case 2:
            field = SortField::Age;
            break;

        case 3:
            field = SortField::Priority;
            break;

        case 4:
            field = SortField::ArrivalOrder;
            break;

        default:
            field = SortField::ID;
            break;
        }

        bool ascending =
            sortOrder->currentIndex() == 0;

        patients =
            patientManager->getSortedPatients(
                field,
                ascending);
    }

    // Block Selection Signals During Refresh

    QSignalBlocker blocker(patientTable);

    patientTable->clearContents();

    patientTable->setRowCount(0);

    int selectedRow = -1;

    int filterIndex =
        statusFilter->currentIndex();

    for (const Patient& patient : patients)
    {
        QString name =
            QString::fromStdString(
                patient.name);

        QString status =
            QString::fromStdString(
                patient.status);

        // Search by Name

        if (!query.isEmpty() &&
            !numericSearch &&
            !name.contains(
                query,
                Qt::CaseInsensitive))
        {
            continue;
        }

        // Apply Status Filters

        if (filterIndex == 1 &&
            status != "Waiting")
        {
            continue;
        }

        if (filterIndex == 2 &&
            status != "Under Treatment")
        {
            continue;
        }

        if (filterIndex == 3 &&
            status != "Completed")
        {
            continue;
        }

        if (filterIndex == 4 &&
            (status != "Waiting" ||
             patient.priority < 3))
        {
            continue;
        }

        if (filterIndex == 5 &&
            (status != "Waiting" ||
             patient.priority >= 3))
        {
            continue;
        }

        // Add Patient Row

        int row =
            patientTable->rowCount();

        patientTable->insertRow(row);

        QTableWidgetItem *idItem =
            new QTableWidgetItem(
                QString::number(patient.id));

        idItem->setData(
            Qt::UserRole,
            patient.id);

        idItem->setTextAlignment(
            Qt::AlignCenter);

        patientTable->setItem(
            row, 0, idItem);

        patientTable->setItem(
            row, 1,
            new QTableWidgetItem(name));

        QTableWidgetItem *ageItem =
            new QTableWidgetItem(
                QString::number(patient.age));

        ageItem->setTextAlignment(
            Qt::AlignCenter);

        patientTable->setItem(
            row, 2, ageItem);

        patientTable->setItem(
            row, 3,
            new QTableWidgetItem(
                QString::fromStdString(
                    patient.gender)));

        QString condition =
            QString::fromStdString(
                patient.disease);

        QTableWidgetItem *conditionItem =
            new QTableWidgetItem(condition);

        conditionItem->setToolTip(
            condition);

        patientTable->setItem(
            row, 4, conditionItem);

        // Priority Color

        QTableWidgetItem *priorityItem =
            new QTableWidgetItem(
                getPriorityName(
                    patient.priority));

        priorityItem->setForeground(
            QBrush(QColor(
                getPriorityColor(
                    patient.priority))));

        QFont priorityFont =
            priorityItem->font();

        priorityFont.setBold(true);

        priorityItem->setFont(
            priorityFont);

        patientTable->setItem(
            row, 5, priorityItem);

        // Status Color

        QTableWidgetItem *statusItem =
            new QTableWidgetItem(status);

        statusItem->setForeground(
            QBrush(QColor(
                getStatusColor(status))));

        patientTable->setItem(
            row, 6, statusItem);

        if (patient.id == selectedId)
        {
            selectedRow = row;
        }
    }

    // Restore Selection

    if (selectedRow >= 0)
    {
        patientTable->selectRow(
            selectedRow);
    }
    else
    {
        patientTable->clearSelection();
    }

    int total =
        patientManager->getStats()
            .totalPatients;

    recordCountLabel->setText(
        QString("Showing %1 of %2 patients")
            .arg(patientTable->rowCount())
            .arg(total));

    updateActionButtons();
}

// Get Selected Patient ID

int PatientRecordsPage::getSelectedPatientId() const
{
    int row =
        patientTable->currentRow();

    if (row < 0 ||
        !patientTable->item(row, 0) ||
        !patientTable->item(row, 0)->isSelected())
    {
        return -1;
    }

    return patientTable->item(row, 0)
        ->data(Qt::UserRole).toInt();
}

// View Patient Details

void PatientRecordsPage::viewPatient()
{
    if (patientManager == nullptr)
    {
        return;
    }

    int id = getSelectedPatientId();

    const Patient *patient =
        patientManager->searchPatient(id);

    if (patient == nullptr)
    {
        showMessage(
            "Please select a patient.",
            false);

        return;
    }

    QDialog dialog(this);

    dialog.setWindowTitle(
        "Patient Details");

    dialog.resize(480, 420);

    QVBoxLayout *layout =
        new QVBoxLayout(&dialog);

    QLabel *title =
        new QLabel(
            QString("Patient #%1")
                .arg(patient->id));

    title->setObjectName(
        "sectionTitle");

    layout->addWidget(title);

    QFormLayout *form =
        new QFormLayout();

    auto addDetail =
        [form](const QString& label,
               const QString& value)
    {
        QLabel *valueLabel =
            new QLabel(value);

        valueLabel->setTextFormat(
            Qt::PlainText);

        valueLabel->setWordWrap(true);

        valueLabel->setTextInteractionFlags(
            Qt::TextSelectableByMouse);

        form->addRow(
            label,
            valueLabel);
    };

    addDetail(
        "Patient ID:",
        QString::number(patient->id));

    addDetail(
        "Name:",
        QString::fromStdString(
            patient->name));

    addDetail(
        "Age:",
        QString::number(patient->age));

    addDetail(
        "Gender:",
        QString::fromStdString(
            patient->gender));

    addDetail(
        "Condition:",
        QString::fromStdString(
            patient->disease));

    addDetail(
        "Priority:",
        getPriorityName(
            patient->priority));

    addDetail(
        "Status:",
        QString::fromStdString(
            patient->status));

    addDetail(
        "Arrival Order:",
        QString::number(
            patient->arrivalOrder));

    layout->addLayout(form);

    layout->addStretch();

    QPushButton *closeButton =
        new QPushButton("Close");

    connect(
        closeButton,
        &QPushButton::clicked,
        &dialog,
        &QDialog::accept);

    layout->addWidget(closeButton);

    dialog.exec();
}

// Edit Patient

void PatientRecordsPage::editPatient()
{
    if (patientManager == nullptr)
    {
        return;
    }

    int id = getSelectedPatientId();

    const Patient *record =
        patientManager->searchPatient(id);

    if (record == nullptr)
    {
        showMessage(
            "Please select a patient.",
            false);

        return;
    }

    Patient patient = *record;

    QDialog dialog(this);

    dialog.setWindowTitle(
        "Edit Patient");

    dialog.resize(520, 520);

    QVBoxLayout *layout =
        new QVBoxLayout(&dialog);

    QLabel *title =
        new QLabel(
            QString("Edit Patient #%1")
                .arg(id));

    title->setObjectName(
        "sectionTitle");

    layout->addWidget(title);

    QFormLayout *form =
        new QFormLayout();

    form->setSpacing(14);

    // Name Input

    QLineEdit *nameInput =
        new QLineEdit(
            QString::fromStdString(
                patient.name));

    nameInput->setMaxLength(100);

    form->addRow(
        "Full Name:",
        nameInput);

    // Age Input

    QLineEdit *ageInput =
        new QLineEdit(
            QString::number(
                patient.age));

    ageInput->setMaxLength(3);

    ageInput->setValidator(
        new QIntValidator(
            0, 120, ageInput));

    form->addRow(
        "Age:",
        ageInput);

    // Gender Input

    QComboBox *genderInput =
        new QComboBox();

    genderInput->addItems({
        "Male",
        "Female",
        "Other",
        "Prefer not to say"
    });

    QString oldGender =
        QString::fromStdString(
            patient.gender);

    if (genderInput->findText(
            oldGender) == -1)
    {
        genderInput->addItem(
            oldGender);
    }

    genderInput->setCurrentText(
        oldGender);

    form->addRow(
        "Gender:",
        genderInput);

    // Condition Input

    QTextEdit *diseaseInput =
        new QTextEdit();

    diseaseInput->setAcceptRichText(false);

    diseaseInput->setPlainText(
        QString::fromStdString(
            patient.disease));

    diseaseInput->setMaximumHeight(110);

    form->addRow(
        "Condition:",
        diseaseInput);

    // Priority Input

    QComboBox *priorityInput =
        new QComboBox();

    for (int i = 1; i <= 5; i++)
    {
        priorityInput->addItem(
            getPriorityName(i), i);
    }

    priorityInput->setCurrentIndex(
        patient.priority - 1);

    form->addRow(
        "Priority:",
        priorityInput);

    // Status Information

    QLabel *statusLabel =
        new QLabel(
            QString::fromStdString(
                patient.status));

    statusLabel->setTextFormat(
        Qt::PlainText);

    form->addRow(
        "Current Status:",
        statusLabel);

    layout->addLayout(form);

    QLabel *hint =
        new QLabel(
            "Changing the priority of a waiting patient "
            "automatically updates their queue.");

    hint->setObjectName(
        "secondaryText");

    hint->setWordWrap(true);

    layout->addWidget(hint);

    layout->addStretch();

    QDialogButtonBox *buttons =
        new QDialogButtonBox(
            QDialogButtonBox::Save |
            QDialogButtonBox::Cancel);

    layout->addWidget(buttons);

    connect(
        buttons,
        &QDialogButtonBox::rejected,
        &dialog,
        &QDialog::reject);

    // Validate and Save Changes

    connect(
        buttons,
        &QDialogButtonBox::accepted,
        &dialog,
        [&]()
        {
            QString name =
                nameInput->text().trimmed();

            bool validAge = false;

            int age =
                ageInput->text()
                    .toInt(&validAge);

            QString gender =
                genderInput->currentText();

            QString disease =
                diseaseInput->toPlainText()
                    .trimmed();

            int priority =
                priorityInput->currentData()
                    .toInt();

            if (name.isEmpty() ||
                !validAge ||
                !ageInput->hasAcceptableInput() ||
                age < 0 ||
                age > 120 ||
                disease.isEmpty() ||
                disease.length() > 1000)
            {
                QMessageBox::warning(
                    &dialog,
                    "Invalid Information",
                    "Please enter a valid name, age "
                    "and medical condition.");

                return;
            }

            bool updated =
                patientManager->updatePatient(
                    id,
                    name.toStdString(),
                    age,
                    gender.toStdString(),
                    disease.toStdString(),
                    priority);

            if (!updated)
            {
                QMessageBox::warning(
                    &dialog,
                    "Update Failed",
                    QString::fromStdString(
                        patientManager
                            ->getLastError()));

                return;
            }

            dialog.accept();
        });

    if (dialog.exec() == QDialog::Accepted)
    {
        refreshData();

        showMessage(
            QString(
                "Patient #%1 updated successfully.")
                .arg(id),
            true);

        emit recordsChanged();
    }
}

// Delete Patient

void PatientRecordsPage::deletePatient()
{
    if (patientManager == nullptr)
    {
        return;
    }

    int id = getSelectedPatientId();

    const Patient *patient =
        patientManager->searchPatient(id);

    if (patient == nullptr)
    {
        showMessage(
            "Please select a patient.",
            false);

        return;
    }

    QString name =
        QString::fromStdString(
            patient->name);

    QMessageBox confirmation(this);

    confirmation.setIcon(
        QMessageBox::Warning);

    confirmation.setWindowTitle(
        "Delete Patient");

    confirmation.setTextFormat(
        Qt::PlainText);

    confirmation.setText(
        QString(
            "Delete patient #%1 (%2)?\n\n"
            "This removes the patient from all "
            "active records and queues.")
            .arg(id)
            .arg(name));

    confirmation.setStandardButtons(
        QMessageBox::Yes |
        QMessageBox::No);

    confirmation.setDefaultButton(
        QMessageBox::No);

    if (confirmation.exec() !=
        QMessageBox::Yes)
    {
        return;
    }

    if (!patientManager->deletePatient(id))
    {
        showMessage(
            QString::fromStdString(
                patientManager->getLastError()),
            false);

        return;
    }

    refreshData();

    showMessage(
        QString(
            "Patient #%1 deleted successfully. "
            "Use Undo to restore the record.")
            .arg(id),
        true);

    emit recordsChanged();
}

// Complete Treatment

void PatientRecordsPage::completeTreatment()
{
    if (patientManager == nullptr)
    {
        return;
    }

    int id = getSelectedPatientId();

    const Patient *patient =
        patientManager->searchPatient(id);

    if (patient == nullptr)
    {
        showMessage(
            "Please select a patient.",
            false);

        return;
    }

    if (patient->status != "Under Treatment")
    {
        showMessage(
            "Only patients under treatment "
            "can be marked as completed.",
            false);

        return;
    }

    QMessageBox::StandardButton result =
        QMessageBox::question(
            this,
            "Complete Treatment",
            QString(
                "Mark treatment for patient #%1 "
                "as completed?")
                .arg(id),
            QMessageBox::Yes |
                QMessageBox::No,
            QMessageBox::No);

    if (result != QMessageBox::Yes)
    {
        return;
    }

    if (!patientManager->completeTreatment(id))
    {
        showMessage(
            QString::fromStdString(
                patientManager->getLastError()),
            false);

        return;
    }

    refreshData();

    showMessage(
        QString(
            "Treatment completed for patient #%1.")
            .arg(id),
        true);

    emit recordsChanged();
}

// Undo Last Action

void PatientRecordsPage::undoAction()
{
    if (patientManager == nullptr)
    {
        return;
    }

    if (!patientManager->canUndo())
    {
        showMessage(
            "No action is available to undo.",
            false);

        return;
    }

    std::vector<Action> actions =
        patientManager->getStackData();

    QString description =
        actions.empty()
            ? "Last operation"
            : QString::fromStdString(
                  actions.front().description);

    QMessageBox confirmation(this);

    confirmation.setWindowTitle(
        "Undo Last Action");

    confirmation.setIcon(
        QMessageBox::Question);

    confirmation.setTextFormat(
        Qt::PlainText);

    confirmation.setText(
        QString("Undo this operation?\n\n%1")
            .arg(description));

    confirmation.setStandardButtons(
        QMessageBox::Yes |
        QMessageBox::No);

    confirmation.setDefaultButton(
        QMessageBox::No);

    if (confirmation.exec() !=
        QMessageBox::Yes)
    {
        return;
    }

    if (!patientManager->undoLastAction())
    {
        showMessage(
            QString::fromStdString(
                patientManager->getLastError()),
            false);

        return;
    }

    refreshData();

    showMessage(
        "Last action undone successfully.",
        true);

    emit recordsChanged();
}

// Reset Search and Filters

void PatientRecordsPage::resetFilters()
{
    QSignalBlocker statusBlocker(
        statusFilter);

    QSignalBlocker sortBlocker(
        sortFilter);

    QSignalBlocker orderBlocker(
        sortOrder);

    searchInput->clear();

    statusFilter->setCurrentIndex(0);

    sortFilter->setCurrentIndex(0);

    sortOrder->setCurrentIndex(0);

    messageLabel->hide();

    refreshData();
}

// Enable or Disable Action Buttons

void PatientRecordsPage::updateActionButtons()
{
    int id = getSelectedPatientId();

    const Patient *patient =
        patientManager != nullptr
            ? patientManager->searchPatient(id)
            : nullptr;

    bool selected =
        patient != nullptr;

    viewButton->setEnabled(selected);

    editButton->setEnabled(selected);

    deleteButton->setEnabled(selected);

    completeButton->setEnabled(
        selected &&
        patient->status == "Under Treatment");

    undoButton->setEnabled(
        patientManager != nullptr &&
        patientManager->canUndo());
}

// Priority Names

QString PatientRecordsPage::getPriorityName(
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

QString PatientRecordsPage::getPriorityColor(
    int priority) const
{
    switch (priority)
    {
    case 1:
        return "#16a34a";

    case 2:
        return "#3b82f6";

    case 3:
        return "#d97706";

    case 4:
        return "#ea580c";

    case 5:
        return "#dc2626";

    default:
        return "#64748b";
    }
}

// Status Colors

QString PatientRecordsPage::getStatusColor(
    const QString& status) const
{
    if (status == "Waiting")
    {
        return "#d97706";
    }

    if (status == "Under Treatment")
    {
        return "#0891b2";
    }

    if (status == "Completed")
    {
        return "#16a34a";
    }

    return "#64748b";
}

// Display Feedback Message

void PatientRecordsPage::showMessage(
    const QString& message,
    bool success)
{
    messageLabel->setText(message);

    if (success)
    {
        messageLabel->setStyleSheet(
            "background-color: #dcfce7;"
            "color: #166534;"
            "padding: 14px;"
            "border-radius: 8px;"
            "font-weight: bold;");
    }
    else
    {
        messageLabel->setStyleSheet(
            "background-color: #fee2e2;"
            "color: #991b1b;"
            "padding: 14px;"
            "border-radius: 8px;"
            "font-weight: bold;");
    }

    messageLabel->show();
}
