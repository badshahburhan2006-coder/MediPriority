
#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "patient.h"
#include <string>
#include <vector>

class PatientList
{
private:

    struct Node
    {
        Patient data;
        Node* next;

        Node(const Patient& patient)
        {
            data = patient;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;
    int count;

public:

    PatientList();
    ~PatientList();

    PatientList(const PatientList&) = delete;
    PatientList& operator=(const PatientList&) = delete;

    bool insert(const Patient& patient);
    bool remove(int id);

    Patient* search(int id);

    bool update(const Patient& patient);

    bool updateStatus(int id, const std::string& status);

    std::vector<Patient> getAllPatients() const;

    int size() const;
    bool isEmpty() const;

    void clear();
};

#endif
