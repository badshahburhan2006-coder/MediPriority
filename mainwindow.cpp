#include "mainwindow.h"
#include "dashboardpage.h"
#include "addpatientpage.h"
#include "patientrecordspage.h"
#include "emergencypage.h"
#include "waitingqueuepage.h"
#include "dsavisualizerpage.h"
#include "analyticspage.h"
#include "activitylogpage.h"
#include "settingspage.h"
#include "thememanager.h"

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QScreen>
#include <QStatusBar>
#include <QSettings>
#include <QMessageBox>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    pageNames = QStringList{
        "Dashboard",
        "Add Patient",
        "Patient Records",
        "Emergency",
        "Waiting Queue",
        "DSA Visualizer",
        "Analytics",
        "Activity Log",
        "Settings"
    };

    pageDescriptions = QStringList{
        "Overview of hospital operations",
        "Register a new patient",
        "Manage and search patient records",
        "Manage high priority patients",
        "Manage normal waiting patients",
        "Explore the internal data structures",
        "View detailed patient statistics",
        "Monitor system operations",
        "Manage preferences and data storage"
    };

    setWindowTitle(
        "MediPriority | Hospital Emergency Management"
        );

    setMinimumSize(880, 560);

    QScreen *screen = QApplication::primaryScreen();

    if (screen)
    {
        QRect area = screen->availableGeometry();

        resize(
            qMin(1280, area.width() - 40),
            qMin(800, area.height() - 60)
            );
    }
    else
    {
        resize(1200, 700);
    }

    loadPreferences();

    setupUI();
    setupConnections();
    applyTheme();

    initializeStorage();

    refreshAllPages();
    navigateTo(0);

    statusBar()->showMessage(storageMessage);
}

void MainWindow::setupUI()
{
    centralContainer = new QWidget(this);
    setCentralWidget(centralContainer);

    QHBoxLayout *rootLayout =
        new QHBoxLayout(centralContainer);

    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    setupSidebar();

    mainContent = new QWidget(centralContainer);
    mainContent->setObjectName("mainContent");

    QVBoxLayout *contentLayout =
        new QVBoxLayout(mainContent);

    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    setupTopBar();
    setupPages();

    contentLayout->addWidget(topBar);
    contentLayout->addWidget(pageStack, 1);

    rootLayout->addWidget(sidebar);
    rootLayout->addWidget(mainContent, 1);
}

void MainWindow::setupSidebar()
{
    sidebar = new QWidget(centralContainer);

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    QVBoxLayout *layout = new QVBoxLayout(sidebar);

    layout->setContentsMargins(16, 24, 16, 18);
    layout->setSpacing(10);

    QLabel *brand = new QLabel("MediPriority");
    brand->setObjectName("brandTitle");

    QLabel *subtitle = new QLabel(
        "Hospital Management"
        );

    subtitle->setObjectName("brandSubtitle");

    layout->addWidget(brand);
    layout->addWidget(subtitle);
    layout->addSpacing(20);

    QLabel *menuLabel = new QLabel("WORKSPACE");
    menuLabel->setObjectName("menuTitle");

    layout->addWidget(menuLabel);

    navigationGroup = new QButtonGroup(this);
    navigationGroup->setExclusive(true);

    QScrollArea *scroll = new QScrollArea(sidebar);

    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    scroll->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
        );

    QWidget *menuWidget = new QWidget;

    QVBoxLayout *menuLayout =
        new QVBoxLayout(menuWidget);

    menuLayout->setContentsMargins(0, 0, 0, 0);
    menuLayout->setSpacing(6);

    for (int i = 0; i < pageNames.size(); ++i)
    {
        QPushButton *button =
            new QPushButton(pageNames[i]);

        button->setObjectName("navButton");
        button->setCheckable(true);
        button->setMinimumHeight(42);

        button->setCursor(
            Qt::PointingHandCursor
            );

        navigationGroup->addButton(button, i);

        navigationButtons.append(button);

        menuLayout->addWidget(button);
    }

    menuLayout->addStretch();

    scroll->setWidget(menuWidget);

    layout->addWidget(scroll, 1);

    QLabel *footer = new QLabel(
        "DSA Project\nMediPriority v1.0"
        );

    footer->setObjectName("sidebarFooter");

    layout->addWidget(footer);
}

void MainWindow::setupTopBar()
{
    topBar = new QWidget(mainContent);
    topBar->setObjectName("topBar");

    QHBoxLayout *layout = new QHBoxLayout(topBar);

    layout->setContentsMargins(24, 16, 24, 16);

    QVBoxLayout *titleLayout = new QVBoxLayout;

    titleLayout->setSpacing(4);

    pageTitle = new QLabel("Dashboard");
    pageTitle->setObjectName("pageTitle");

    pageSubtitle = new QLabel(pageDescriptions[0]);

    pageSubtitle->setObjectName("pageSubtitle");
    pageSubtitle->setWordWrap(true);

    titleLayout->addWidget(pageTitle);
    titleLayout->addWidget(pageSubtitle);

    themeButton = new QPushButton("Dark Mode");

    themeButton->setObjectName("themeButton");
    themeButton->setCursor(Qt::PointingHandCursor);
    themeButton->setMinimumHeight(38);

    layout->addLayout(titleLayout, 1);
    layout->addWidget(themeButton);
}

void MainWindow::setupPages()
{
    pageStack = new QStackedWidget(mainContent);

    dashboardPage = new DashboardPage(
        &patientManager
        );

    addPatientPage = new AddPatientPage(
        &patientManager
        );

    patientRecordsPage = new PatientRecordsPage(
        &patientManager
        );

    emergencyPage = new EmergencyPage(
        &patientManager
        );

    waitingQueuePage = new WaitingQueuePage(
        &patientManager
        );

    visualizerPage = new DSAVisualizerPage(
        &patientManager
        );

    analyticsPage = new AnalyticsPage(
        &patientManager
        );

    activityLogPage = new ActivityLogPage(
        &patientManager
        );

    settingsPage = new SettingsPage;

    pageStack->addWidget(dashboardPage);
    pageStack->addWidget(addPatientPage);
    pageStack->addWidget(patientRecordsPage);
    pageStack->addWidget(emergencyPage);
    pageStack->addWidget(waitingQueuePage);
    pageStack->addWidget(visualizerPage);
    pageStack->addWidget(analyticsPage);
    pageStack->addWidget(activityLogPage);
    pageStack->addWidget(settingsPage);
}

void MainWindow::setupConnections()
{
    connect(
        navigationGroup,
        &QButtonGroup::idClicked,
        this,
        &MainWindow::navigateTo
        );

    connect(
        themeButton,
        &QPushButton::clicked,
        this,
        &MainWindow::toggleTheme
        );

    connect(
        dashboardPage,
        &DashboardPage::addPatientRequested,
        this,
        [this]()
        {
            navigateTo(1);
        }
        );

    connect(
        dashboardPage,
        &DashboardPage::emergencyPageRequested,
        this,
        [this]()
        {
            navigateTo(3);
        }
        );

    connect(
        dashboardPage,
        &DashboardPage::callNextRequested,
        this,
        [this]()
        {
            if (patientManager.callNextPatient())
            {
                handleRecordsChanged(
                    "Next patient called successfully"
                    );
            }
            else
            {
                statusBar()->showMessage(
                    QString::fromStdString(
                        patientManager.getLastError()
                        ),
                    5000
                    );
            }
        }
        );

    connect(
        addPatientPage,
        &AddPatientPage::patientRegistered,
        this,
        [this](int id)
        {
            handleRecordsChanged(
                QString("Patient #%1 registered")
                    .arg(id)
                );
        }
        );

    connect(
        addPatientPage,
        &AddPatientPage::dashboardRequested,
        this,
        [this]()
        {
            navigateTo(0);
        }
        );

    connect(
        patientRecordsPage,
        &PatientRecordsPage::recordsChanged,
        this,
        [this]()
        {
            handleRecordsChanged(
                "Patient records updated"
                );
        }
        );

    connect(
        patientRecordsPage,
        &PatientRecordsPage::addPatientRequested,
        this,
        [this]()
        {
            navigateTo(1);
        }
        );

    auto connectQueuePage = [this](EmergencyPage *page)
    {
        connect(
            page,
            &EmergencyPage::recordsChanged,
            this,
            [this]()
            {
                handleRecordsChanged(
                    "Patient status updated"
                    );
            }
            );

        connect(
            page,
            &EmergencyPage::patientRecordsRequested,
            this,
            [this]()
            {
                navigateTo(2);
            }
            );

        connect(
            page,
            &EmergencyPage::addPatientRequested,
            this,
            [this]()
            {
                navigateTo(1);
            }
            );
    };

    connectQueuePage(emergencyPage);
    connectQueuePage(waitingQueuePage);

    // SETTINGS CONNECTIONS

    connect(
        settingsPage,
        &SettingsPage::darkModeChanged,
        this,
        &MainWindow::setDarkModePreference
        );

    connect(
        settingsPage,
        &SettingsPage::autoSaveChanged,
        this,
        &MainWindow::setAutoSavePreference
        );

    connect(
        settingsPage,
        &SettingsPage::saveRequested,
        this,
        [this]()
        {
            saveData();
        }
        );

    connect(
        settingsPage,
        &SettingsPage::reloadRequested,
        this,
        &MainWindow::loadSavedData
        );

    connect(
        settingsPage,
        &SettingsPage::backupRequested,
        this,
        &MainWindow::createBackup
        );
}

void MainWindow::navigateTo(int index)
{
    if (index < 0 || index >= pageStack->count())
        return;

    currentPage = index;

    pageStack->setCurrentIndex(index);

    pageTitle->setText(pageNames[index]);

    pageSubtitle->setText(
        pageDescriptions[index]
        );

    navigationButtons[index]->setChecked(true);

    switch (index)
    {
    case 0:
        dashboardPage->refreshData();
        break;

    case 1:
        addPatientPage->refreshData();
        break;

    case 2:
        patientRecordsPage->refreshData();
        break;

    case 3:
        emergencyPage->refreshData();
        break;

    case 4:
        waitingQueuePage->refreshData();
        break;

    case 5:
        visualizerPage->refreshData();
        break;

    case 6:
        analyticsPage->refreshData();
        break;

    case 7:
        activityLogPage->refreshData();
        break;

    case 8:
        refreshStorageInfo();
        break;
    }
}

void MainWindow::refreshAllPages()
{
    dashboardPage->refreshData();
    addPatientPage->refreshData();
    patientRecordsPage->refreshData();
    emergencyPage->refreshData();
    waitingQueuePage->refreshData();

    analyticsPage->refreshData();
    activityLogPage->refreshData();

    if (currentPage == 5)
        visualizerPage->refreshData();

    refreshStorageInfo();
}

void MainWindow::applyTheme()
{
    qApp->setStyleSheet(
        ThemeManager::getStyleSheet(darkMode)
        );

    sidebar->setStyleSheet(R"(

        QWidget {
            background-color: #0F172A;
            color: #CBD5E1;
        }

        QLabel {
            background: transparent;
        }

        QLabel#brandTitle {
            color: #FFFFFF;
            font-size: 23px;
            font-weight: bold;
        }

        QLabel#brandSubtitle {
            color: #94A3B8;
        }

        QLabel#menuTitle {
            color: #94A3B8;
            font-weight: bold;
        }

        QLabel#sidebarFooter {
            color: #94A3B8;
        }

        QPushButton#navButton {
            background: transparent;
            color: #CBD5E1;
            border: none;
            border-radius: 8px;
            padding: 10px 12px;
            text-align: left;
            font-weight: 500;
        }

        QPushButton#navButton:hover {
            background-color: #1E293B;
            color: white;
        }

        QPushButton#navButton:checked {
            background-color: #0D9488;
            color: white;
            font-weight: bold;
        }

        QScrollArea {
            border: none;
        }

        QScrollBar:vertical {
            background-color: #0F172A;
            width: 6px;
        }

        QScrollBar::handle:vertical {
            background-color: #475569;
            border-radius: 3px;
            min-height: 25px;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }

    )");

    dashboardPage->setDarkMode(darkMode);
    visualizerPage->setDarkMode(darkMode);
    analyticsPage->setDarkMode(darkMode);

    themeButton->setText(
        darkMode ? "Light Mode" : "Dark Mode"
        );

    settingsPage->setPreferences(
        darkMode,
        autoSaveEnabled
        );
}

void MainWindow::toggleTheme()
{
    setDarkModePreference(!darkMode);
}

void MainWindow::loadPreferences()
{
    QSettings settings(
        "MediPriorityProject",
        "MediPriority"
        );

    darkMode = settings.value(
                           "darkMode", false
                           ).toBool();

    autoSaveEnabled = settings.value(
                                  "autoSave", true
                                  ).toBool();
}

void MainWindow::savePreferences()
{
    QSettings settings(
        "MediPriorityProject",
        "MediPriority"
        );

    settings.setValue("darkMode", darkMode);

    settings.setValue(
        "autoSave",
        autoSaveEnabled
        );
}

void MainWindow::setDarkModePreference(
    bool enabled
    )
{
    darkMode = enabled;

    savePreferences();
    applyTheme();
}

void MainWindow::setAutoSavePreference(
    bool enabled
    )
{
    autoSaveEnabled = enabled;

    savePreferences();

    settingsPage->setPreferences(
        darkMode,
        autoSaveEnabled
        );

    if (enabled && dirty)
    {
        saveData();
    }
    else
    {
        statusBar()->showMessage(
            enabled
                ? "Automatic saving enabled"
                : "Automatic saving disabled",
            5000
            );
    }
}

// AUTOMATIC DATA LOADING

void MainWindow::initializeStorage()
{
    if (dataStorage.fileExists())
    {
        if (dataStorage.load(patientManager))
        {
            dirty = false;
            storageBlocked = false;

            storageMessage =
                "Saved patient data loaded successfully.";
        }
        else
        {
            storageBlocked = true;

            storageMessage =
                "Unable to load saved data: " +
                dataStorage.getLastError();

            QMessageBox::warning(
                this,
                "Storage Warning",
                storageMessage +
                    "\n\nAutomatic overwriting of the "
                    "existing data file has been blocked."
                );
        }
    }
    else
    {
        storageMessage =
            "Ready. No previous saved data found.";
    }

    refreshStorageInfo();
}

void MainWindow::refreshStorageInfo()
{
    settingsPage->setStorageInfo(
        dataStorage.getFilePath(),
        dataStorage.fileExists(),
        storageMessage
        );
}

// DATA SAVING

bool MainWindow::saveData()
{
    if (storageBlocked && dataStorage.fileExists())
    {
        storageMessage =
            "Save blocked: the previous JSON file "
            "could not be loaded. Preserve and repair "
            "or rename that file before saving.";

        refreshStorageInfo();

        statusBar()->showMessage(storageMessage);

        return false;
    }

    if (!dataStorage.fileExists())
        storageBlocked = false;

    if (dataStorage.save(patientManager))
    {
        dirty = false;

        storageMessage =
            "Patient data saved successfully.";

        refreshStorageInfo();

        statusBar()->showMessage(
            storageMessage, 5000
            );

        return true;
    }

    storageMessage =
        "Save failed: " +
        dataStorage.getLastError();

    refreshStorageInfo();

    statusBar()->showMessage(storageMessage);

    return false;
}

// MANUAL DATA LOADING

void MainWindow::loadSavedData()
{
    if (!dataStorage.fileExists())
    {
        storageMessage =
            "No saved data file is available.";

        refreshStorageInfo();

        statusBar()->showMessage(
            storageMessage, 5000
            );

        return;
    }

    if (dirty)
    {
        auto answer = QMessageBox::question(
            this,
            "Load Saved Data",
            "Unsaved changes will be replaced "
            "by the last saved data. Continue?",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

        if (answer != QMessageBox::Yes)
            return;
    }

    if (dataStorage.load(patientManager))
    {
        dirty = false;
        storageBlocked = false;

        storageMessage =
            "Saved records loaded successfully.";

        refreshAllPages();
    }
    else
    {
        storageBlocked = true;

        storageMessage =
            "Load failed: " +
            dataStorage.getLastError();

        refreshStorageInfo();
    }

    statusBar()->showMessage(
        storageMessage, 5000
        );
}

// BACKUP

void MainWindow::createBackup()
{
    if (!dataStorage.fileExists() || dirty)
    {
        storageMessage =
            "Please save current patient data "
            "before creating a backup.";
    }
    else if (storageBlocked)
    {
        storageMessage =
            "Backup blocked because the saved "
            "data file could not be loaded.";
    }
    else if (dataStorage.createBackup())
    {
        storageMessage =
            "Data backup created successfully.";
    }
    else
    {
        storageMessage =
            "Backup failed: " +
            dataStorage.getLastError();
    }

    refreshStorageInfo();

    statusBar()->showMessage(
        storageMessage, 5000
        );
}

// HANDLE PATIENT RECORD CHANGES

void MainWindow::handleRecordsChanged(
    const QString &message
    )
{
    dirty = true;

    QString result = message;

    if (autoSaveEnabled)
    {
        if (saveData())
        {
            result += " | Saved";
        }
        else
        {
            result += " | Auto-save failed";
        }
    }
    else
    {
        storageMessage =
            "Unsaved changes. Automatic saving "
            "is disabled.";
    }

    refreshAllPages();

    statusBar()->showMessage(
        result, 5000
        );
}

// HANDLE APPLICATION EXIT

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (!dirty)
    {
        event->accept();
        return;
    }

    auto answer = QMessageBox::warning(
        this,
        "Unsaved Patient Data",
        "There are unsaved patient records. "
        "Would you like to save before closing?",
        QMessageBox::Save |
            QMessageBox::Discard |
            QMessageBox::Cancel,
        QMessageBox::Save
        );

    if (answer == QMessageBox::Save)
    {
        if (saveData())
        {
            event->accept();
        }
        else
        {
            QMessageBox::warning(
                this,
                "Unable to Save",
                storageMessage
                );

            event->ignore();
        }
    }
    else if (answer == QMessageBox::Discard)
    {
        event->accept();
    }
    else
    {
        event->ignore();
    }
}