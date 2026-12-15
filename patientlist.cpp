
#include "patientlist.h"

// Constructor
PatientList::PatientList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}

// Destructor
PatientList::~PatientList()
{
    clear();
}

// Insert patient at tail
bool PatientList::insert(const Patient& patient)
{
    if (search(patient.id) != nullptr)
    {
        return false;
    }

    Node* newNode = new Node(patient);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }

    count++;
    return true;
}

// Search patient by ID
Patient* PatientList::search(int id)
{
    Node* temp = head;

    while (temp != nullptr)
    {
        if (temp->data.id == id)
        {
            return &temp->data;
        }

        temp = temp->next;
    }

    return nullptr;
}

// Remove patient by ID
bool PatientList::remove(int id)
{
    Node* temp = head;
    Node* prev = nullptr;

    while (temp != nullptr)
    {
        if (temp->data.id == id)
        {
            if (prev == nullptr)
            {
                head = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            if (temp == tail)
            {
                tail = prev;
            }

            delete temp;
            count--;

            return true;
        }

        prev = temp;
        temp = temp->next;
    }

    return false;
}

// Update patient information
bool PatientList::update(const Patient& patient)
{
    Patient* existing = search(patient.id);

    if (existing == nullptr)
    {
        return false;
    }

    *existing = patient;

    return true;
}

// Update patient status
bool PatientList::updateStatus(
    int id, const std::string& status)
{
    Patient* patient = search(id);

    if (patient == nullptr)
    {
        return false;
    }

    patient->status = status;

    return true;
}

// Return all patient records
std::vector<Patient> PatientList::getAllPatients() const
{
    std::vector<Patient> patients;

    Node* temp = head;

    while (temp != nullptr)
    {
        patients.push_back(temp->data);
        temp = temp->next;
    }

    return patients;
}

// Return total patients
int PatientList::size() const
{
    return count;
}

// Check whether list is empty
bool PatientList::isEmpty() const
{
    return head == nullptr;
}

// Delete all nodes
void PatientList::clear()
{
    while (head != nullptr)
    {
        Node* temp = head;

        head = head->next;

        delete temp;
    }

    tail = nullptr;
    count = 0;
}
