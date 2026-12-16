
#ifndef EMERGENCYPAGE_H
#define EMERGENCYPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>

#include "patientmanager.h"

class EmergencyPage : public QWidget
{
    Q_OBJECT

public:

    explicit EmergencyPage(
        PatientManager *manager,
        QWidget *parent = nullptr);

    void refreshData();

signals:

    void recordsChanged();

    void patientRecordsRequested();

    void addPatientRequested();

protected:

    EmergencyPage(
        PatientManager *manager,
        bool emergencyMode,
        QWidget *parent);

private:

    PatientManager *patientManager;

    bool emergencyMode;

    QLabel *waitingCountLabel;
    QLabel *criticalCountLabel;
    QLabel *nextPatientLabel;
    QLabel *messageLabel;
    QLabel *emptyLabel;

    QPushButton *callNextButton;

    QTableWidget *queueTable;

    void setupUI();

    void callNextPatient();

    QString priorityName(int priority) const;

    QString priorityColor(int priority) const;

    void showMessage(
        const QString& message,
        bool success);
};

#endif
