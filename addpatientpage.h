
#ifndef ADDPATIENTPAGE_H
#define ADDPATIENTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>
#include <QButtonGroup>
#include <QFrame>

#include "patientmanager.h"

class AddPatientPage : public QWidget
{
    Q_OBJECT

public:

    explicit AddPatientPage(
        PatientManager *manager,
        QWidget *parent = nullptr);

    void refreshData();

signals:

    void patientRegistered(int patientId);

    void dashboardRequested();

private:

    PatientManager *patientManager;

    QLineEdit *patientIdInput;
    QLineEdit *nameInput;
    QLineEdit *ageInput;

    QComboBox *genderInput;
    QTextEdit *diseaseInput;

    QButtonGroup *priorityGroup;

    QLabel *queueInfoLabel;
    QLabel *messageLabel;

    QPushButton *registerButton;
    QPushButton *clearButton;
    QPushButton *backButton;

    void setupUI();

    QWidget* createPatientForm();

    QWidget* createPrioritySection();

    QWidget* createActionSection();

    void registerPatient();

    void clearForm();

    void updateQueueInfo();

    void showMessage(
        const QString& message,
        bool success);
};

#endif
