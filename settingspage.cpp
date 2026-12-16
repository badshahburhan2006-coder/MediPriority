#include "settingspage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QCheckBox>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>
#include <QSignalBlocker>

SettingsPage::SettingsPage(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void SettingsPage::setupUI()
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

    QVBoxLayout *layout =
        new QVBoxLayout(content);

    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    // APPEARANCE

    QFrame *appearanceCard = new QFrame;
    appearanceCard->setObjectName("card");

    QVBoxLayout *appearance =
        new QVBoxLayout(appearanceCard);

    appearance->setContentsMargins(20, 20, 20, 20);
    appearance->setSpacing(12);

    QLabel *appearanceTitle =
        new QLabel("Appearance");

    appearanceTitle->setObjectName(
        "sectionTitle"
        );

    darkModeCheck = new QCheckBox(
        "Enable Dark Mode"
        );

    darkModeCheck->setCursor(
        Qt::PointingHandCursor
        );

    QLabel *appearanceNote = new QLabel(
        "Your theme preference will be remembered."
        );

    appearanceNote->setObjectName(
        "secondaryText"
        );

    appearanceNote->setWordWrap(true);

    appearance->addWidget(appearanceTitle);
    appearance->addWidget(darkModeCheck);
    appearance->addWidget(appearanceNote);

    layout->addWidget(appearanceCard);

    // DATA STORAGE

    QFrame *storageCard = new QFrame;
    storageCard->setObjectName("card");

    QVBoxLayout *storage =
        new QVBoxLayout(storageCard);

    storage->setContentsMargins(20, 20, 20, 20);
    storage->setSpacing(12);

    QLabel *storageTitle = new QLabel(
        "Data Storage"
        );

    storageTitle->setObjectName("sectionTitle");

    autoSaveCheck = new QCheckBox(
        "Automatically save patient records"
        );

    QLabel *storageLocation = new QLabel(
        "JSON Storage Location"
        );

    storageLocation->setObjectName("formLabel");

    storagePathLabel = new QLabel;
    storagePathLabel->setObjectName("secondaryText");
    storagePathLabel->setWordWrap(true);

    storagePathLabel->setTextInteractionFlags(
        Qt::TextSelectableByMouse
        );

    storageStatusLabel = new QLabel;
    storageStatusLabel->setWordWrap(true);

    messageLabel = new QLabel;
    messageLabel->setWordWrap(true);

    QHBoxLayout *buttons = new QHBoxLayout;

    QPushButton *saveButton =
        new QPushButton("Save Data");

    QPushButton *loadButton =
        new QPushButton("Load Saved Data");

    QPushButton *backupButton =
        new QPushButton("Create Backup");

    saveButton->setObjectName("successButton");
    loadButton->setObjectName("secondaryButton");
    backupButton->setObjectName("infoButton");

    buttons->addWidget(saveButton);
    buttons->addWidget(loadButton);
    buttons->addWidget(backupButton);
    buttons->addStretch();

    storage->addWidget(storageTitle);
    storage->addWidget(autoSaveCheck);
    storage->addSpacing(8);
    storage->addWidget(storageLocation);
    storage->addWidget(storagePathLabel);
    storage->addWidget(storageStatusLabel);
    storage->addLayout(buttons);
    storage->addWidget(messageLabel);

    layout->addWidget(storageCard);

    // ABOUT

    QFrame *aboutCard = new QFrame;
    aboutCard->setObjectName("card");

    QVBoxLayout *about =
        new QVBoxLayout(aboutCard);

    about->setContentsMargins(20, 20, 20, 20);

    QLabel *aboutTitle = new QLabel(
        "About MediPriority"
        );

    aboutTitle->setObjectName("sectionTitle");

    QLabel *details = new QLabel(
        "Version 1.0.0\n"
        "Hospital Emergency Management System\n"
        "Data Structures and Algorithms Project\n"
        "Built using C++, Qt Widgets and CMake\n"
        "University of Lahore"
        );

    details->setWordWrap(true);

    QLabel *notice = new QLabel(
        "Academic demonstration project. "
        "Use fictional patient records only."
        );

    notice->setObjectName("secondaryText");
    notice->setWordWrap(true);

    about->addWidget(aboutTitle);
    about->addWidget(details);
    about->addSpacing(8);
    about->addWidget(notice);

    layout->addWidget(aboutCard);
    layout->addStretch();

    scroll->setWidget(content);
    root->addWidget(scroll);

    connect(
        darkModeCheck,
        &QCheckBox::toggled,
        this,
        &SettingsPage::darkModeChanged
        );

    connect(
        autoSaveCheck,
        &QCheckBox::toggled,
        this,
        &SettingsPage::autoSaveChanged
        );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &SettingsPage::saveRequested
        );

    connect(
        loadButton,
        &QPushButton::clicked,
        this,
        &SettingsPage::reloadRequested
        );

    connect(
        backupButton,
        &QPushButton::clicked,
        this,
        &SettingsPage::backupRequested
        );
}

void SettingsPage::setPreferences(
    bool darkMode,
    bool autoSave
    )
{
    QSignalBlocker themeBlocker(darkModeCheck);
    QSignalBlocker saveBlocker(autoSaveCheck);

    darkModeCheck->setChecked(darkMode);
    autoSaveCheck->setChecked(autoSave);
}

void SettingsPage::setStorageInfo(
    const QString &path,
    bool fileExists,
    const QString &message
    )
{
    storagePathLabel->setText(path);

    storageStatusLabel->setText(
        fileExists
            ? "Saved data file exists."
            : "No saved data file yet."
        );

    messageLabel->setText(message);
}