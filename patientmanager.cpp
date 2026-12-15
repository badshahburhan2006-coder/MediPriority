
#include "patientmanager.h"

#include <algorithm>
#include <limits>
#include <set>

// Constructor
PatientManager::PatientManager()
{
    nextPatientId = 101;
    nextArrivalOrder = 1;
}

// Validate patient information
bool PatientManager::validatePatient(
    const Patient& patient)
{
    lastError.clear();

    if (patient.name.find_first_not_of(
            " \t\r\n") == std::string::npos)
    {
        lastError = "Patient name is required.";
        return false;
    }

    if (patient.age < 0 || patient.age > 120)
    {
        lastError = "Invalid patient age.";
        return false;
    }

    if (patient.gender.find_first_not_of(
            " \t\r\n") == std::string::npos)
    {
        lastError = "Gender is required.";
        return false;
    }

    if (patient.disease.find_first_not_of(
            " \t\r\n") == std::string::npos)
    {
        lastError = "Disease or condition is required.";
        return false;
    }

    if (patient.priority < 1 ||
        patient.priority > 5)
    {
        lastError = "Priority must be between 1 and 5.";
        return false;
    }

    return true;
}

// Insert patient into primary structures
bool PatientManager::insertRecord(
    const Patient& patient)
{
    if (!patientList.insert(patient))
    {
        lastError = "Patient ID already exists.";
        return false;
    }

    Patient* storedPatient =
        patientList.search(patient.id);

    if (!hashTable.insert(storedPatient))
    {
        patientList.remove(patient.id);

        lastError = "Hash table insertion failed.";

        return false;
    }

    if (!patientBST.insert(patient.id))
    {
        hashTable.remove(patient.id);

        patientList.remove(patient.id);

        lastError = "BST insertion failed.";

        return false;
    }

    return true;
}

// Remove patient from primary structures
bool PatientManager::removeRecord(int id)
{
    if (hashTable.search(id) == nullptr)
    {
        lastError = "Patient not found.";

        return false;
    }

    // Remove pointer before deleting actual record
    hashTable.remove(id);

    patientBST.remove(id);

    patientList.remove(id);

    return true;
}

// Synchronize emergency heap and normal queue
void PatientManager::rebuildWaitingStructures()
{
    emergencyHeap = MaxHeap();

    waitingQueue.clear();

    auto patients = PatientSorter::sort(
        patientList.getAllPatients(),
        SortField::ArrivalOrder,
        true);

    for (const Patient& patient : patients)
    {
        if (patient.status != "Waiting")
        {
            continue;
        }

        if (patient.priority >= 3)
        {
            emergencyHeap.insert(patient);
        }
        else
        {
            waitingQueue.enqueue(patient.id);
        }
    }
}

// Add activity log entry
void PatientManager::addActivity(
    const std::string& message)
{
    activityLog.push_back(message);
}

// Register new patient
int PatientManager::registerPatient(
    const std::string& name,
    int age,
    const std::string& gender,
    const std::string& disease,
    int priority)
{
    lastError.clear();

    if (nextPatientId ==
            std::numeric_limits<int>::max() ||
        nextArrivalOrder ==
            std::numeric_limits<int>::max())
    {
        lastError = "Patient ID limit reached.";
        return -1;
    }

    Patient patient(
        nextPatientId,
        name,
        age,
        gender,
        disease,
        priority,
        nextArrivalOrder);

    if (!validatePatient(patient))
    {
        return -1;
    }

    if (!insertRecord(patient))
    {
        return -1;
    }

    nextPatientId++;
    nextArrivalOrder++;

    rebuildWaitingStructures();

    actionStack.push({
        ActionType::Add,
        Patient(),
        patient,
        "Register Patient " +
            std::to_string(patient.id)
    });

    addActivity(
        "Registered patient #" +
        std::to_string(patient.id) +
        " - " + patient.name);

    return patient.id;
}

// Search patient using hash table
const Patient* PatientManager::searchPatient(
    int id) const
{
    return hashTable.search(id);
}

// Update existing patient
bool PatientManager::updatePatient(
    int id,
    const std::string& name,
    int age,
    const std::string& gender,
    const std::string& disease,
    int priority)
{
    lastError.clear();

    Patient* existing = hashTable.search(id);

    if (existing == nullptr)
    {
        lastError = "Patient not found.";
        return false;
    }

    Patient previous = *existing;

    Patient updated = previous;

    updated.name = name;
    updated.age = age;
    updated.gender = gender;
    updated.disease = disease;
    updated.priority = priority;

    if (!validatePatient(updated))
    {
        return false;
    }

    patientList.update(updated);

    rebuildWaitingStructures();

    actionStack.push({
        ActionType::Update,
        previous,
        updated,
        "Update Patient " +
            std::to_string(id)
    });

    addActivity(
        "Updated patient #" +
        std::to_string(id));

    return true;
}

// Delete patient
bool PatientManager::deletePatient(int id)
{
    lastError.clear();

    Patient* existing = hashTable.search(id);

    if (existing == nullptr)
    {
        lastError = "Patient not found.";
        return false;
    }

    Patient previous = *existing;

    if (!removeRecord(id))
    {
        return false;
    }

    rebuildWaitingStructures();

    actionStack.push({
        ActionType::Delete,
        previous,
        Patient(),
        "Delete Patient " +
            std::to_string(id)
    });

    addActivity(
        "Deleted patient #" +
        std::to_string(id));

    return true;
}

// Change patient status to Under Treatment
bool PatientManager::callPatient(int id)
{
    Patient* existing = hashTable.search(id);

    if (existing == nullptr)
    {
        lastError = "Patient not found.";
        return false;
    }

    if (existing->status != "Waiting")
    {
        lastError = "Patient is not waiting.";
        return false;
    }

    Patient previous = *existing;

    patientList.updateStatus(
        id, "Under Treatment");

    Patient updated = *existing;

    rebuildWaitingStructures();

    actionStack.push({
        ActionType::CallPatient,
        previous,
        updated,
        "Call Patient " +
            std::to_string(id)
    });

    addActivity(
        "Called patient #" +
        std::to_string(id) +
        " for treatment");

    return true;
}

// Call highest-priority emergency patient
bool PatientManager::callNextEmergency()
{
    lastError.clear();

    if (emergencyHeap.isEmpty())
    {
        lastError = "No emergency patients waiting.";
        return false;
    }

    Patient next = emergencyHeap.peek();

    return callPatient(next.id);
}

// Call first normal waiting patient
bool PatientManager::callNextNormal()
{
    lastError.clear();

    if (waitingQueue.isEmpty())
    {
        lastError = "No normal patients waiting.";
        return false;
    }

    int id = waitingQueue.peek();

    return callPatient(id);
}

// Automatically select next patient
bool PatientManager::callNextPatient()
{
    lastError.clear();

    if (!emergencyHeap.isEmpty())
    {
        return callNextEmergency();
    }

    if (!waitingQueue.isEmpty())
    {
        return callNextNormal();
    }

    lastError = "No patients waiting.";

    return false;
}

// Complete patient treatment
bool PatientManager::completeTreatment(int id)
{
    lastError.clear();

    Patient* existing = hashTable.search(id);

    if (existing == nullptr)
    {
        lastError = "Patient not found.";
        return false;
    }

    if (existing->status != "Under Treatment")
    {
        lastError = "Patient must be under treatment.";
        return false;
    }

    Patient previous = *existing;

    patientList.updateStatus(
        id, "Completed");

    Patient updated = *existing;

    actionStack.push({
        ActionType::CompleteTreatment,
        previous,
        updated,
        "Complete Treatment " +
            std::to_string(id)
    });

    addActivity(
        "Completed treatment of patient #" +
        std::to_string(id));

    return true;
}

// Undo latest operation
bool PatientManager::undoLastAction()
{
    lastError.clear();

    if (actionStack.isEmpty())
    {
        lastError = "No actions available to undo.";
        return false;
    }

    Action action = actionStack.peek();

    bool success = false;

    switch (action.type)
    {
    case ActionType::Add:

        success = removeRecord(
            action.updatedPatient.id);

        break;

    case ActionType::Delete:

        success = insertRecord(
            action.previousPatient);

        break;

    case ActionType::Update:

    case ActionType::CallPatient:

    case ActionType::CompleteTreatment:

        success = patientList.update(
            action.previousPatient);

        break;
    }

    if (!success)
    {
        lastError = "Undo operation failed.";
        return false;
    }

    actionStack.pop();

    rebuildWaitingStructures();

    addActivity(
        "Undo: " + action.description);

    return true;
}

// Check undo availability
bool PatientManager::canUndo() const
{
    return !actionStack.isEmpty();
}

// Return all patient records
std::vector<Patient>
PatientManager::getAllPatients() const
{
    return patientList.getAllPatients();
}

// Return sorted patient records
std::vector<Patient>
PatientManager::getSortedPatients(
    SortField field,
    bool ascending) const
{
    return PatientSorter::sort(
        patientList.getAllPatients(),
        field,
        ascending);
}

// Return emergency patients in treatment order
std::vector<Patient>
PatientManager::getEmergencyPatients() const
{
    MaxHeap temporaryHeap = emergencyHeap;

    std::vector<Patient> patients;

    while (!temporaryHeap.isEmpty())
    {
        patients.push_back(
            temporaryHeap.extractMax());
    }

    return patients;
}

// Return normal waiting patients in FIFO order
std::vector<Patient>
PatientManager::getWaitingPatients() const
{
    std::vector<Patient> patients;

    for (int id : waitingQueue.getQueue())
    {
        const Patient* patient =
            hashTable.search(id);

        if (patient != nullptr)
        {
            patients.push_back(*patient);
        }
    }

    return patients;
}

// Calculate dashboard statistics
DashboardStats PatientManager::getStats() const
{
    DashboardStats stats;

    auto patients = patientList.getAllPatients();

    stats.totalPatients = patientList.size();

    stats.emergencyPatients = emergencyHeap.size();

    stats.normalWaiting = waitingQueue.size();

    for (const Patient& patient : patients)
    {
        if (patient.priority >= 1 &&
            patient.priority <= 5)
        {
            stats.priorityCounts[
                patient.priority - 1]++;
        }

        if (patient.status == "Under Treatment")
        {
            stats.underTreatment++;
        }

        if (patient.status == "Completed")
        {
            stats.completedPatients++;
        }

        if (patient.priority == 5 &&
            patient.status == "Waiting")
        {
            stats.criticalPatients++;
        }
    }

    return stats;
}

// Return latest error
std::string PatientManager::getLastError() const
{
    return lastError;
}

// Return activity history
std::vector<std::string>
PatientManager::getActivityLog() const
{
    return activityLog;
}

// Heap visualization data
std::vector<Patient>
PatientManager::getHeapData() const
{
    return emergencyHeap.getHeap();
}

// Queue visualization data
std::vector<int>
PatientManager::getQueueData() const
{
    return waitingQueue.getQueue();
}

// Stack visualization data
std::vector<Action>
PatientManager::getStackData() const
{
    return actionStack.getActions();
}

// Hash table visualization data
std::vector<std::vector<int>>
PatientManager::getHashTableData() const
{
    return hashTable.getBuckets();
}

// BST traversals
std::vector<int>
PatientManager::getBSTInorder() const
{
    return patientBST.inorder();
}

std::vector<int>
PatientManager::getBSTPreorder() const
{
    return patientBST.preorder();
}

std::vector<int>
PatientManager::getBSTPostorder() const
{
    return patientBST.postorder();
}

// BST height
int PatientManager::getBSTHeight() const
{
    return patientBST.height();
}

// Hash table capacity
int PatientManager::getHashCapacity() const
{
    return hashTable.getCapacity();
}

// Hash table load factor
double PatientManager::getHashLoadFactor() const
{
    return hashTable.loadFactor();
}

// Restore saved patient records
bool PatientManager::restorePatients(
    const std::vector<Patient>& patients)
{
    lastError.clear();

    std::set<int> ids;
    std::set<int> arrivalOrders;

    // Validate before replacing current data
    for (const Patient& patient : patients)
    {
        if (!validatePatient(patient))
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
            lastError = "Invalid saved patient ID or arrival.";
            return false;
        }

        if (!ids.insert(patient.id).second ||
            !arrivalOrders.insert(
                              patient.arrivalOrder).second)
        {
            lastError = "Duplicate saved patient data.";
            return false;
        }

        if (patient.status != "Waiting" &&
            patient.status != "Under Treatment" &&
            patient.status != "Completed")
        {
            lastError = "Invalid saved patient status.";
            return false;
        }
    }

    clearAll();

    for (const Patient& patient : patients)
    {
        if (!insertRecord(patient))
        {
            return false;
        }

        nextPatientId = std::max(
            nextPatientId,
            patient.id + 1);

        nextArrivalOrder = std::max(
            nextArrivalOrder,
            patient.arrivalOrder + 1);
    }

    rebuildWaitingStructures();

    addActivity("Saved patient records restored.");

    return true;
}

// Return next ID
int PatientManager::getNextPatientId() const
{
    return nextPatientId;
}

// Return next arrival number
int PatientManager::getNextArrivalOrder() const
{
    return nextArrivalOrder;
}

// Restore saved counters without reusing old IDs
bool PatientManager::restoreCounters(
    int patientId,
    int arrivalOrder)
{
    if (patientId < nextPatientId ||
        arrivalOrder < nextArrivalOrder)
    {
        lastError = "Invalid saved counters.";
        return false;
    }

    nextPatientId = patientId;
    nextArrivalOrder = arrivalOrder;

    return true;
}

// Clear complete system
void PatientManager::clearAll()
{
    hashTable.clear();

    patientList.clear();

    emergencyHeap = MaxHeap();

    waitingQueue.clear();

    actionStack.clear();

    patientBST.clear();

    activityLog.clear();

    nextPatientId = 101;

    nextArrivalOrder = 1;

    lastError.clear();
}

// Restore saved activity history
void PatientManager::restoreActivityLog(
    const std::vector<std::string>& activities)
{
    activityLog = activities;

    addActivity("Saved application data loaded.");
}
