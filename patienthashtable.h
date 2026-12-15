
#ifndef PATIENTHASHTABLE_H
#define PATIENTHASHTABLE_H

#include "patient.h"
#include <vector>

class PatientHashTable
{
private:

    struct Node
    {
        int id;
        Patient* patient;
        Node* next;

        Node(Patient* p)
        {
            id = p->id;
            patient = p;
            next = nullptr;
        }
    };

    std::vector<Node*> buckets;

    int capacity;
    int count;

    int hashFunction(int id) const;

    void rehash();

public:

    PatientHashTable(int initialCapacity = 11);

    ~PatientHashTable();

    PatientHashTable(const PatientHashTable&) = delete;

    PatientHashTable& operator=(
        const PatientHashTable&) = delete;

    bool insert(Patient* patient);

    Patient* search(int id) const;

    bool remove(int id);

    int size() const;

    int getCapacity() const;

    double loadFactor() const;

    bool isEmpty() const;

    std::vector<std::vector<int>> getBuckets() const;

    void clear();
};

#endif
