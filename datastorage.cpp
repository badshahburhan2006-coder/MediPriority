
#include "datastorage.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include <QFile>
#include <QSaveFile>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QDateTime>
#include <QJsonParseError>

#include <algorithm>
#include <limits>
#include <set>

// Constructor
DataStorage::DataStorage()
{
    QString directory =
        QStandardPaths::writableLocation(
            QStandardPaths::AppLocalDataLocation);

    directory += "/MediPriorityData";

    filePath = directory + "/patients.json";
}

// Convert Patient object into JSON
QJsonObject DataStorage::patientToJson(
    const Patient& patient) const
{
    QJsonObject object;

    object["id"] = patient.id;

    object["name"] =
        QString::fromStdString(patient.name);

    object["age"] = patient.age;

    object["gender"] =
        QString::fromStdString(patient.gender);

    object["disease"] =
        QString::fromStdString(patient.disease);

    object["priority"] = patient.priority;

    object["arrivalOrder"] =
        patient.arrivalOrder;

    object["status"] =
        QString::fromStdString(patient.status);

    return object;
}

// Convert JSON into Patient object
bool DataStorage::jsonToPatient(
    const QJsonObject& object,
    Patient& patient)
{
    if (!object["id"].isDouble() ||
        !object["name"].isString() ||
        !object["age"].isDouble() ||
        !object["gender"].isString() ||
        !object["disease"].isString() ||
        !object["priority"].isDouble() ||
        !object["arrivalOrder"].isDouble() ||
        !object["status"].isString())
    {
        lastError = "Invalid patient JSON structure.";

        return false;
    }

    patient.id =
        object["id"].toInt(-1);

    patient.name =
        object["name"].toString().toStdString();

    patient.age =
        object["age"].toInt(-1);

    patient.gender =
        object["gender"].toString().toStdString();

    patient.disease =
        object["disease"].toString().toStdString();

    patient.priority =
        object["priority"].toInt(-1);

    patient.arrivalOrder =
        object["arrivalOrder"].toInt(-1);

    patient.status =
        object["status"].toString().toStdString();

    return true;
}

// Save complete application data
bool DataStorage::save(
    const PatientManager& manager)
{
    lastError.clear();

    QFileInfo fileInfo(filePath);

    QDir directory;

    if (!directory.mkpath(
            fileInfo.absolutePath()))
    {
        lastError =
            "Unable to create storage directory.";

        return false;
    }

    QJsonObject root;

    root["version"] = 1;

    root["application"] = "MediPriority";

    root["lastSaved"] =
        QDateTime::currentDateTime()
            .toString(Qt::ISODate);

    root["nextPatientId"] =
        manager.getNextPatientId();

    root["nextArrivalOrder"] =
        manager.getNextArrivalOrder();

    // Save patient records
    QJsonArray patientsArray;

    for (const Patient& patient :
         manager.getAllPatients())
    {
        patientsArray.append(
            patientToJson(patient));
    }

    root["patients"] = patientsArray;

    // Save activity history
    QJsonArray activityArray;

    for (const std::string& activity :
         manager.getActivityLog())
    {
        activityArray.append(
            QString::fromStdString(activity));
    }

    root["activityLog"] = activityArray;

    // Convert into JSON document
    QJsonDocument document(root);

    QByteArray data =
        document.toJson(
            QJsonDocument::Indented);

    // Safe file writing
    QSaveFile file(filePath);

    if (!file.open(QIODevice::WriteOnly))
    {
        lastError = file.errorString();

        return false;
    }

    if (file.write(data) != data.size())
    {
        lastError = file.errorString();

        file.cancelWriting();

        return false;
    }

    if (!file.commit())
    {
        lastError = file.errorString();

        return false;
    }

    return true;
}

// Load saved application data
bool DataStorage::load(
    PatientManager& manager)
{
    lastError.clear();

    // First launch: no saved file
    if (!QFile::exists(filePath))
    {
        return true;
    }

    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly))
    {
        lastError = file.errorString();

        return false;
    }

    QByteArray data = file.readAll();

    if (file.error() != QFileDevice::NoError)
    {
        lastError = file.errorString();

        return false;
    }

    file.close();

    // Parse JSON
    QJsonParseError parseError;

    QJsonDocument document =
        QJsonDocument::fromJson(
            data, &parseError);

    if (parseError.error !=
        QJsonParseError::NoError)
    {
        lastError =
            "Invalid JSON: " +
            parseError.errorString();

        return false;
    }

    if (!document.isObject())
    {
        lastError =
            "Invalid storage file format.";

        return false;
    }

    QJsonObject root = document.object();

    // Validate application and version
    if (root["application"].toString()
            != "MediPriority" ||
        root["version"].toInt(-1) != 1)
    {
        lastError =
            "Unsupported storage file.";

        return false;
    }

    if (!root["patients"].isArray() ||
        !root["activityLog"].isArray() ||
        !root["nextPatientId"].isDouble() ||
        !root["nextArrivalOrder"].isDouble())
    {
        lastError =
            "Required storage fields are missing.";

        return false;
    }

    std::vector<Patient> patients;

    QJsonArray patientsArray =
        root["patients"].toArray();

    int minimumNextId = 101;

    int minimumNextArrival = 1;

    // Read patient records
    for (const QJsonValue& value :
         patientsArray)
    {
        if (!value.isObject())
        {
            lastError =
                "Invalid patient record.";

            return false;
        }

        Patient patient;

        if (!jsonToPatient(
                value.toObject(), patient))
        {
            return false;
        }

        if (patient.id <= 0 ||
            patient.arrivalOrder <= 0 ||
            patient.id ==
                std::numeric_limits<int>::max() ||
            patient.arrivalOrder ==
                std::numeric_limits<int>::max())
        {
            lastError =
                "Invalid saved ID or arrival order.";

            return false;
        }

        minimumNextId = std::max(
            minimumNextId,
            patient.id + 1);

        minimumNextArrival = std::max(
            minimumNextArrival,
            patient.arrivalOrder + 1);

        patients.push_back(patient);
    }

    // Validate saved counters
    int nextId =
        root["nextPatientId"].toInt(-1);

    int nextArrival =
        root["nextArrivalOrder"].toInt(-1);

    if (nextId < minimumNextId ||
        nextArrival < minimumNextArrival)
    {
        lastError =
            "Invalid saved patient counters.";

        return false;
    }

    // Read activity history
    std::vector<std::string> activities;

    QJsonArray activityArray =
        root["activityLog"].toArray();

    for (const QJsonValue& value :
         activityArray)
    {
        if (!value.isString())
        {
            lastError =
                "Invalid activity log entry.";

            return false;
        }

        activities.push_back(
            value.toString().toStdString());
    }

    // Restore patient records
    if (!manager.restorePatients(patients))
    {
        lastError =
            QString::fromStdString(
                manager.getLastError());

        return false;
    }

    // Restore counters
    if (!manager.restoreCounters(
            nextId, nextArrival))
    {
        lastError =
            QString::fromStdString(
                manager.getLastError());

        return false;
    }

    // Restore previous activity history
    manager.restoreActivityLog(activities);

    return true;
}

// Create timestamped backup
bool DataStorage::createBackup()
{
    lastError.clear();

    if (!QFile::exists(filePath))
    {
        lastError =
            "No saved data available for backup.";

        return false;
    }

    QFileInfo fileInfo(filePath);

    QString backupDirectory =
        fileInfo.absolutePath() + "/backups";

    QDir directory;

    if (!directory.mkpath(backupDirectory))
    {
        lastError =
            "Unable to create backup directory.";

        return false;
    }

    QString timestamp =
        QDateTime::currentDateTime()
            .toString("yyyyMMdd_HHmmss_zzz");

    QString backupPath =
        backupDirectory +
        "/patients_" +
        timestamp +
        ".json";

    if (!QFile::copy(
            filePath, backupPath))
    {
        lastError =
            "Unable to create backup file.";

        return false;
    }

    return true;
}

// Check saved file existence
bool DataStorage::fileExists() const
{
    return QFile::exists(filePath);
}

// Return storage location
QString DataStorage::getFilePath() const
{
    return filePath;
}

// Return latest storage error
QString DataStorage::getLastError() const
{
    return lastError;
}
