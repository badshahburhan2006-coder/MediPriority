#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>
#include <QVector>

#include "patientmanager.h"
#include "datastorage.h"

class QWidget;
class QLabel;
class QPushButton;
class QStackedWidget;
class QButtonGroup;
class QCloseEvent;

class DashboardPage;
class AddPatientPage;
class PatientRecordsPage;
class EmergencyPage;
class WaitingQueuePage;
class DSAVisualizerPage;
class AnalyticsPage;
class ActivityLogPage;
class SettingsPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    PatientManager patientManager;
    DataStorage dataStorage;

    bool darkMode = false;
    bool autoSaveEnabled = true;
    bool dirty = false;
    bool storageBlocked = false;

    int currentPage = 0;

    QString storageMessage;

    QWidget *centralContainer;
    QWidget *mainContent;
    QWidget *sidebar;
    QWidget *topBar;

    QStackedWidget *pageStack;

    DashboardPage *dashboardPage;
    AddPatientPage *addPatientPage;
    PatientRecordsPage *patientRecordsPage;
    EmergencyPage *emergencyPage;
    WaitingQueuePage *waitingQueuePage;
    DSAVisualizerPage *visualizerPage;
    AnalyticsPage *analyticsPage;
    ActivityLogPage *activityLogPage;
    SettingsPage *settingsPage;

    QLabel *pageTitle;
    QLabel *pageSubtitle;

    QPushButton *themeButton;
    QButtonGroup *navigationGroup;

    QVector<QPushButton*> navigationButtons;

    QStringList pageNames;
    QStringList pageDescriptions;

    void setupUI();
    void setupSidebar();
    void setupTopBar();
    void setupPages();
    void setupConnections();

    void navigateTo(int index);
    void applyTheme();
    void toggleTheme();
    void refreshAllPages();

    void loadPreferences();
    void savePreferences();

    void initializeStorage();
    void refreshStorageInfo();

    bool saveData();

    void loadSavedData();
    void createBackup();

    void handleRecordsChanged(
        const QString &message
        );

    void setDarkModePreference(bool enabled);
    void setAutoSavePreference(bool enabled);
};

#endif