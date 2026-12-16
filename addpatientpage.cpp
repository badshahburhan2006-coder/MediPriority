
#include "addpatientpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QRadioButton>
#include <QSizePolicy>
#include <QStringList>
#include <QIntValidator>
#include <QStyle>

// Constructor

AddPatientPage::AddPatientPage(
    PatientManager *manager,
    QWidget *parent)
    : QWidget(parent),
    patientManager(manager)
{
    setupUI();
    clearForm();
}

// Main Page Layout

void AddPatientPage::setupUI()
{
    setObjectName("pageContainer");

    QVBoxLayout *rootLayout =
        new QVBoxLayout(this);

    rootLayout->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scrollArea =
        new QScrollArea();

    scrollArea->setWidgetResizable(true);

    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *content = new QWidget();

    content->setObjectName("pageContainer");

    QVBoxLayout *contentLayout =
        new QVBoxLayout(content);

    contentLayout->setContentsMargins(
        24, 24, 24, 24);

    contentLayout->setSpacing(20);

    // Page Header

    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QVBoxLayout *titleLayout =
        new QVBoxLayout();

    QLabel *title =
        new QLabel("Register New Patient");

    title->setObjectName("sectionTitle");

    QLabel *subtitle =
        new QLabel(
            "Enter patient information to create a new record.");

    subtitle->setObjectName("secondaryText");
    subtitle->setWordWrap(true);

    titleLayout->addWidget(title);
    titleLayout->addWidget(subtitle);

    headerLayout->addLayout(titleLayout, 1);

    backButton =
        new QPushButton("Back to Dashboard");

    backButton->setObjectName("secondaryButton");

    backButton->setCursor(
        Qt::PointingHandCursor);

    headerLayout->addWidget(backButton);

    contentLayout->addLayout(headerLayout);

    // Form Sections

    contentLayout->addWidget(
        createPatientForm());

    contentLayout->addWidget(
        createPrioritySection());

    contentLayout->addWidget(
        createActionSection());

    messageLabel = new QLabel();

    messageLabel->setWordWrap(true);

    messageLabel->setTextFormat(Qt::PlainText);

    messageLabel->hide();

    contentLayout->addWidget(messageLabel);

    contentLayout->addStretch();

    scrollArea->setWidget(content);

    rootLayout->addWidget(scrollArea);

    // Button Connections

    connect(
        registerButton,
        &QPushButton::clicked,
        this,
        &AddPatientPage::registerPatient);

    connect(
        clearButton,
        &QPushButton::clicked,
        this,
        &AddPatientPage::clearForm);

    connect(
        backButton,
        &QPushButton::clicked,
        this,
        &AddPatientPage::dashboardRequested);

    connect(
        priorityGroup,
        &QButtonGroup::idClicked,
        this,
        [this](int)
        {
            updateQueueInfo();
        });
}

// Patient Information Form

QWidget* AddPatientPage::createPatientForm()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        22, 22, 22, 22);

    layout->setSpacing(14);

    QLabel *title =
        new QLabel("Patient Information");

    title->setObjectName("sectionTitle");

    layout->addWidget(title);

    QLabel *description =
        new QLabel(
            "Fields marked with * are required.");

    description->setObjectName("secondaryText");

    layout->addWidget(description);

    // Patient ID

    QLabel *idLabel =
        new QLabel(
            "Patient ID (Automatically Generated)");

    idLabel->setObjectName("formLabel");

    layout->addWidget(idLabel);

    patientIdInput = new QLineEdit();

    patientIdInput->setReadOnly(true);

    patientIdInput->setMinimumHeight(42);

    layout->addWidget(patientIdInput);

    // Patient Name

    QLabel *nameLabel =
        new QLabel("Full Name *");

    nameLabel->setObjectName("formLabel");

    layout->addWidget(nameLabel);

    nameInput = new QLineEdit();

    nameInput->setPlaceholderText(
        "Enter patient full name");

    nameInput->setMaxLength(100);

    nameInput->setMinimumHeight(42);

    layout->addWidget(nameInput);

    // Age and Gender

    QGridLayout *detailsLayout =
        new QGridLayout();

    detailsLayout->setHorizontalSpacing(18);

    detailsLayout->setVerticalSpacing(10);

    // Age Label

    QLabel *ageLabel =
        new QLabel("Age *");

    ageLabel->setObjectName("formLabel");

    detailsLayout->addWidget(
        ageLabel, 0, 0);

    // FIXED AGE INPUT

    ageInput = new QLineEdit();

    ageInput->setPlaceholderText(
        "Enter age (0-120)");

    ageInput->setMaxLength(3);

    ageInput->setMinimumHeight(42);

    ageInput->setValidator(
        new QIntValidator(
            0, 120, ageInput));

    ageInput->setInputMethodHints(
        Qt::ImhDigitsOnly);

    detailsLayout->addWidget(
        ageInput, 1, 0);

    // Gender Label

    QLabel *genderLabel =
        new QLabel("Gender *");

    genderLabel->setObjectName("formLabel");

    detailsLayout->addWidget(
        genderLabel, 0, 1);

    // Gender Dropdown

    genderInput = new QComboBox();

    genderInput->addItems({
        "Select gender",
        "Male",
        "Female",
        "Other",
        "Prefer not to say"
    });

    genderInput->setMinimumHeight(42);

    genderInput->setCursor(
        Qt::PointingHandCursor);

    genderInput->setMaxVisibleItems(5);

    // Local dropdown styling

    genderInput->setStyleSheet(
        "QComboBox {"
        "padding-right: 36px;"
        "}"
        "QComboBox::drop-down {"
        "subcontrol-origin: padding;"
        "subcontrol-position: top right;"
        "width: 30px;"
        "border: none;"
        "}"
        "QComboBox::down-arrow {"
        "image: none;"
        "width: 0px;"
        "height: 0px;"
        "}"
        );

    // Explicit dropdown indicator

    QWidget *genderContainer =
        new QWidget();

    QHBoxLayout *genderLayout =
        new QHBoxLayout(genderContainer);

    genderLayout->setContentsMargins(
        0, 0, 0, 0);

    genderLayout->setSpacing(6);

    genderLayout->addWidget(genderInput, 1);

    QPushButton *dropdownButton =
        new QPushButton();

    dropdownButton->setObjectName(
        "secondaryButton");

    dropdownButton->setIcon(
        style()->standardIcon(
            QStyle::SP_ArrowDown));

    dropdownButton->setFixedWidth(42);

    dropdownButton->setMinimumHeight(42);

    dropdownButton->setCursor(
        Qt::PointingHandCursor);

    dropdownButton->setToolTip(
        "Select gender");

    connect(
        dropdownButton,
        &QPushButton::clicked,
        genderInput,
        [this]()
        {
            genderInput->showPopup();
        });

    genderLayout->addWidget(dropdownButton);

    detailsLayout->addWidget(
        genderContainer, 1, 1);

    detailsLayout->setColumnStretch(0, 1);

    detailsLayout->setColumnStretch(1, 1);

    layout->addLayout(detailsLayout);

    // Medical Condition

    QLabel *diseaseLabel =
        new QLabel(
            "Disease / Medical Condition *");

    diseaseLabel->setObjectName("formLabel");

    layout->addWidget(diseaseLabel);

    diseaseInput = new QTextEdit();

    diseaseInput->setPlaceholderText(
        "Enter patient symptoms or medical condition...");

    diseaseInput->setAcceptRichText(false);

    diseaseInput->setMinimumHeight(100);

    diseaseInput->setMaximumHeight(150);

    layout->addWidget(diseaseInput);

    return card;
}

// Priority Selection Section

QWidget* AddPatientPage::createPrioritySection()
{
    QFrame *card = new QFrame();

    card->setObjectName("card");

    QVBoxLayout *layout =
        new QVBoxLayout(card);

    layout->setContentsMargins(
        22, 22, 22, 22);

    layout->setSpacing(12);

    QLabel *title =
        new QLabel("Patient Priority");

    title->setObjectName("sectionTitle");

    layout->addWidget(title);

    QLabel *description =
        new QLabel(
            "Select the priority level for this patient.");

    description->setObjectName("secondaryText");

    description->setWordWrap(true);

    layout->addWidget(description);

    priorityGroup = new QButtonGroup(this);

    priorityGroup->setExclusive(true);

    QStringList names = {
        "P1 - Normal",
        "P2 - Mild",
        "P3 - Moderate",
        "P4 - Severe",
        "P5 - Critical"
    };

    QStringList colors = {
        "#16a34a",
        "#3b82f6",
        "#d97706",
        "#ea580c",
        "#dc2626"
    };

    for (int i = 0; i < 5; i++)
    {
        QFrame *priorityRow = new QFrame();

        priorityRow->setObjectName("card");

        QHBoxLayout *rowLayout =
            new QHBoxLayout(priorityRow);

        rowLayout->setContentsMargins(
            14, 10, 14, 10);

        QRadioButton *radio =
            new QRadioButton(names[i]);

        radio->setCursor(
            Qt::PointingHandCursor);

        radio->setStyleSheet(
            QString(
                "color: %1;"
                "font-size: 14px;"
                "font-weight: bold;")
                .arg(colors[i]));

        priorityGroup->addButton(
            radio, i + 1);

        rowLayout->addWidget(radio);

        rowLayout->addStretch();

        QLabel *queueLabel =
            new QLabel(
                i < 2
                    ? "Normal Queue"
                    : "Emergency Queue");

        queueLabel->setObjectName(
            "secondaryText");

        rowLayout->addWidget(queueLabel);

        layout->addWidget(priorityRow);
    }

    queueInfoLabel = new QLabel();

    queueInfoLabel->setWordWrap(true);

    queueInfoLabel->setMinimumHeight(45);

    layout->addWidget(queueInfoLabel);

    return card;
}

// Register and Clear Buttons

QWidget* AddPatientPage::createActionSection()
{
    QWidget *section = new QWidget();

    QHBoxLayout *layout =
        new QHBoxLayout(section);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->setSpacing(12);

    registerButton =
        new QPushButton("Register Patient");

    registerButton->setMinimumHeight(44);

    registerButton->setCursor(
        Qt::PointingHandCursor);

    clearButton =
        new QPushButton("Clear Form");

    clearButton->setObjectName(
        "secondaryButton");

    clearButton->setMinimumHeight(44);

    clearButton->setCursor(
        Qt::PointingHandCursor);

    layout->addWidget(registerButton, 1);

    layout->addWidget(clearButton);

    return section;
}

// Register Patient

void AddPatientPage::registerPatient()
{
    if (patientManager == nullptr)
    {
        showMessage(
            "Patient manager is unavailable.",
            false);

        return;
    }

    // Read Input Values

    QString name =
        nameInput->text().trimmed();

    // FIXED AGE VALIDATION

    bool ageValid = false;

    int age =
        ageInput->text().trimmed()
            .toInt(&ageValid);

    QString gender =
        genderInput->currentText();

    QString disease =
        diseaseInput->toPlainText().trimmed();

    int priority =
        priorityGroup->checkedId();

    // Validate Name

    if (name.isEmpty())
    {
        showMessage(
            "Please enter the patient name.",
            false);

        nameInput->setFocus();

        return;
    }

    // Validate Age

    if (!ageValid ||
        !ageInput->hasAcceptableInput() ||
        age < 0 ||
        age > 120)
    {
        showMessage(
            "Please enter a valid age between 0 and 120.",
            false);

        ageInput->setFocus();

        return;
    }

    // Validate Gender

    if (genderInput->currentIndex() == 0)
    {
        showMessage(
            "Please select a gender.",
            false);

        genderInput->setFocus();

        return;
    }

    // Validate Condition

    if (disease.isEmpty())
    {
        showMessage(
            "Please enter the medical condition.",
            false);

        diseaseInput->setFocus();

        return;
    }

    if (disease.length() > 1000)
    {
        showMessage(
            "Medical condition must not exceed 1000 characters.",
            false);

        return;
    }

    // Validate Priority

    if (priority < 1 || priority > 5)
    {
        showMessage(
            "Please select a valid priority.",
            false);

        return;
    }

    // Register in Backend

    int patientId =
        patientManager->registerPatient(
            name.toStdString(),
            age,
            gender.toStdString(),
            disease.toStdString(),
            priority);

    if (patientId == -1)
    {
        showMessage(
            QString::fromStdString(
                patientManager->getLastError()),
            false);

        return;
    }

    QString queueName =
        priority >= 3
            ? "Emergency Queue"
            : "Normal Waiting Queue";

    clearForm();

    showMessage(
        QString(
            "Patient %1 registered successfully! "
            "Patient ID: %2 | Assigned to: %3")
            .arg(name)
            .arg(patientId)
            .arg(queueName),
        true);

    emit patientRegistered(patientId);
}

// Clear Form

void AddPatientPage::clearForm()
{
    nameInput->clear();

    // FIXED AGE RESET

    ageInput->clear();

    genderInput->setCurrentIndex(0);

    diseaseInput->clear();

    if (priorityGroup->button(1))
    {
        priorityGroup->button(1)
        ->setChecked(true);
    }

    messageLabel->clear();

    messageLabel->hide();

    refreshData();

    updateQueueInfo();

    nameInput->setFocus();
}

// Refresh Patient ID

void AddPatientPage::refreshData()
{
    if (patientManager == nullptr)
    {
        return;
    }

    patientIdInput->setText(
        QString::number(
            patientManager->getNextPatientId()));
}

// Update Queue Information

void AddPatientPage::updateQueueInfo()
{
    int priority =
        priorityGroup->checkedId();

    if (priority >= 3)
    {
        queueInfoLabel->setText(
            "Emergency Queue: Patient will be "
            "scheduled using the Max Heap "
            "priority system.");

        queueInfoLabel->setStyleSheet(
            "background-color: #fee2e2;"
            "color: #991b1b;"
            "padding: 12px;"
            "border-radius: 8px;"
            "font-weight: bold;");
    }
    else
    {
        queueInfoLabel->setText(
            "Normal Waiting Queue: Patient will "
            "be scheduled using the FIFO "
            "(First In, First Out) system.");

        queueInfoLabel->setStyleSheet(
            "background-color: #dcfce7;"
            "color: #166534;"
            "padding: 12px;"
            "border-radius: 8px;"
            "font-weight: bold;");
    }
}

// Display Success or Error Message

void AddPatientPage::showMessage(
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
