
#ifndef PATIENTMANAGER_H
#define PATIENTMANAGER_H

#include "patient.h"
#include "patientlist.h"
#include "patienthashtable.h"
#include "maxheap.h"
#include "patientqueue.h"
#include "actionstack.h"
#include "patientbst.h"
#include "patientsorter.h"

#include <string>
#include <vector>

// Dashboard statistics
struct DashboardStats
{
    int totalPatients = 0;
    int emergencyPatients = 0;
    int normalWaiting = 0;
    int underTreatment = 0;
    int completedPatients = 0;
    int criticalPatients = 0;

    int priorityCounts[5] = {};
};

class PatientManager
{
private:

    PatientList patientList;
    PatientHashTable hashTable;
    MaxHeap emergencyHeap;
    PatientQueue waitingQueue;
    ActionStack actionStack;
    PatientBST patientBST;

    std::vector<std::string> activityLog;

    int nextPatientId;
    int nextArrivalOrder;

    std::string lastError;

    bool validatePatient(
        const Patient& patient);

    bool insertRecord(
        const Patient& patient);

    bool removeRecord(int id);

    void rebuildWaitingStructures();

    void addActivity(
        const std::string& message);

    bool callPatient(int id);

public:

    PatientManager();

    // Patient management
    int registerPatient(
        const std::string& name,
        int age,
        const std::string& gender,
        const std::string& disease,
        int priority);

    bool updatePatient(
        int id,
        const std::string& name,
        int age,
        const std::string& gender,
        const std::string& disease,
        int priority);

    bool deletePatient(int id);

    const Patient* searchPatient(int id) const;

    // Treatment management
    bool callNextEmergency();

    bool callNextNormal();

    bool callNextPatient();

    bool completeTreatment(int id);

    // Undo management
    bool undoLastAction();

    bool canUndo() const;

    // Patient records
    std::vector<Patient> getAllPatients() const;

    std::vector<Patient> getSortedPatients(
        SortField field,
        bool ascending = true) const;

    std::vector<Patient> getEmergencyPatients() const;

    std::vector<Patient> getWaitingPatients() const;

    // Dashboard statistics
    DashboardStats getStats() const;

    std::string getLastError() const;

    std::vector<std::string> getActivityLog() const;
    void restoreActivityLog(
        const std::vector<std::string>& activities);
    // DSA visualization
    std::vector<Patient> getHeapData() const;

    std::vector<int> getQueueData() const;

    std::vector<Action> getStackData() const;

    std::vector<std::vector<int>>
    getHashTableData() const;

    std::vector<int> getBSTInorder() const;

    std::vector<int> getBSTPreorder() const;

    std::vector<int> getBSTPostorder() const;

    int getBSTHeight() const;

    int getHashCapacity() const;

    double getHashLoadFactor() const;

    // Storage support
    bool restorePatients(
        const std::vector<Patient>& patients);

    int getNextPatientId() const;

    int getNextArrivalOrder() const;

    bool restoreCounters(
        int patientId,
        int arrivalOrder);

    void clearAll();
};

#endif
