
#ifndef DATASTORAGE_H
#define DATASTORAGE_H

#include "patientmanager.h"

#include <QString>
#include <QJsonObject>

class DataStorage
{
private:

    QString filePath;
    QString lastError;

    QJsonObject patientToJson(
        const Patient& patient) const;

    bool jsonToPatient(
        const QJsonObject& object,
        Patient& patient);

public:

    DataStorage();

    bool save(const PatientManager& manager);

    bool load(PatientManager& manager);

    bool createBackup();

    bool fileExists() const;

    QString getFilePath() const;

    QString getLastError() const;
};

#endif
