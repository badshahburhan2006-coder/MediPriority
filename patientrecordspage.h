
#ifndef PATIENTRECORDSPAGE_H
#define PATIENTRECORDSPAGE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>

#include "patientmanager.h"

class PatientRecordsPage : public QWidget
{
    Q_OBJECT

public:

    explicit PatientRecordsPage(
        PatientManager *manager,
        QWidget *parent = nullptr);

    void refreshData();

signals:

    void recordsChanged();

    void addPatientRequested();

private:

    PatientManager *patientManager;

    QLineEdit *searchInput;

    QComboBox *statusFilter;
    QComboBox *sortFilter;
    QComboBox *sortOrder;

    QTableWidget *patientTable;

    QLabel *recordCountLabel;
    QLabel *messageLabel;

    QPushButton *searchButton;
    QPushButton *resetButton;
    QPushButton *addButton;
    QPushButton *viewButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *completeButton;
    QPushButton *undoButton;

    // UI Functions

    void setupUI();

    QWidget* createHeader();

    QWidget* createFilterSection();

    QWidget* createTableSection();

    QWidget* createActionSection();

    // Patient Operations

    void viewPatient();

    void editPatient();

    void deletePatient();

    void completeTreatment();

    void undoAction();

    void resetFilters();

    void updateActionButtons();

    int getSelectedPatientId() const;

    QString getPriorityName(int priority) const;

    QString getPriorityColor(int priority) const;

    QString getStatusColor(
        const QString& status) const;

    void showMessage(
        const QString& message,
        bool success);
};

#endif
