#ifndef ACTIVITYLOGPAGE_H
#define ACTIVITYLOGPAGE_H

#include <QWidget>
#include "patientmanager.h"

class QLineEdit;
class QTableWidget;
class QLabel;

class ActivityLogPage : public QWidget
{
    Q_OBJECT

public:
    explicit ActivityLogPage(
        PatientManager *manager,
        QWidget *parent = nullptr
        );

    void refreshData();

private:
    PatientManager *patientManager;

    QLineEdit *searchEdit;
    QTableWidget *table;
    QLabel *countLabel;

    void setupUI();

    QString actionType(
        const QString &entry
        ) const;
};

#endif