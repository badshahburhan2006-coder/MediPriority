
#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QTableWidget>
#include <QColor>

#include "patientmanager.h"
#include "chartwidget.h"

class DashboardPage : public QWidget
{
    Q_OBJECT

public:

    explicit DashboardPage(
        PatientManager *manager,
        QWidget *parent = nullptr);

    void refreshData();

    void setDarkMode(bool enabled);

signals:

    void addPatientRequested();

    void callNextRequested();

    void emergencyPageRequested();

private:

    PatientManager *patientManager;

    bool darkMode;

    // Statistics Labels

    QLabel *totalPatientsLabel;

    QLabel *emergencyPatientsLabel;

    QLabel *normalWaitingLabel;

    QLabel *underTreatmentLabel;

    QLabel *completedPatientsLabel;

    QLabel *criticalPatientsLabel;

    // Charts

    ChartWidget *priorityChart;

    ChartWidget *statusChart;

    // Emergency Table

    QTableWidget *emergencyTable;

    QLabel *emptyQueueLabel;

    // Action Buttons

    QPushButton *addPatientButton;

    QPushButton *callNextButton;

    QPushButton *viewEmergencyButton;

    // UI Functions

    void setupUI();

    QWidget* createOverviewHeader();

    QWidget* createStatisticsSection();

    QWidget* createChartsSection();

    QWidget* createEmergencySection();

    QFrame* createStatCard(
        const QString& title,
        const QString& description,
        const QColor& color,
        QLabel *&valueLabel);

    // Data Functions

    void refreshStatistics();

    void refreshCharts();

    void refreshEmergencyTable();

    QString getPriorityName(int priority) const;

    QColor getPriorityColor(int priority) const;
};

#endif
