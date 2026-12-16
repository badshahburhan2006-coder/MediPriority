#ifndef ANALYTICSPAGE_H
#define ANALYTICSPAGE_H

#include <QWidget>
#include "patientmanager.h"

class ChartWidget;
class QLabel;

class AnalyticsPage : public QWidget
{
    Q_OBJECT

public:
    explicit AnalyticsPage(
        PatientManager *manager,
        QWidget *parent = nullptr
        );

    void refreshData();
    void setDarkMode(bool enabled);

private:
    PatientManager *patientManager;

    QLabel *totalLabel;
    QLabel *completionLabel;
    QLabel *averageAgeLabel;

    ChartWidget *priorityChart;
    ChartWidget *statusChart;
    ChartWidget *ageChart;
    ChartWidget *genderChart;

    void setupUI();
};

#endif