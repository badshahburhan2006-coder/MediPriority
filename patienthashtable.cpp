
#include "patienthashtable.h"

// Constructor
PatientHashTable::PatientHashTable(int initialCapacity)
{
    capacity = initialCapacity > 0
                   ? initialCapacity : 11;

    count = 0;

    buckets.resize(capacity, nullptr);
}

// Destructor
PatientHashTable::~PatientHashTable()
{
    clear();
}

// Hash function
int PatientHashTable::hashFunction(int id) const
{
    int index = id % capacity;

    if (index < 0)
    {
        index += capacity;
    }

    return index;
}

// Insert patient
bool PatientHashTable::insert(Patient* patient)
{
    if (patient == nullptr)
    {
        return false;
    }

    if (search(patient->id) != nullptr)
    {
        return false;
    }

    if (static_cast<double>(count + 1)
            / capacity > 0.75)
    {
        rehash();
    }

    int index = hashFunction(patient->id);

    Node* newNode = new Node(patient);

    newNode->next = buckets[index];

    buckets[index] = newNode;

    count++;

    return true;
}

// Search patient
Patient* PatientHashTable::search(int id) const
{
    int index = hashFunction(id);

    Node* temp = buckets[index];

    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            return temp->patient;
        }

        temp = temp->next;
    }

    return nullptr;
}

// Remove patient from hash table
bool PatientHashTable::remove(int id)
{
    int index = hashFunction(id);

    Node* temp = buckets[index];
    Node* prev = nullptr;

    while (temp != nullptr)
    {
        if (temp->id == id)
        {
            if (prev == nullptr)
            {
                buckets[index] = temp->next;
            }
            else
            {
                prev->next = temp->next;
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

// Increase hash table capacity
void PatientHashTable::rehash()
{
    int newCapacity = capacity * 2 + 1;

    std::vector<Node*> newBuckets(
        newCapacity, nullptr);

    for (int i = 0; i < capacity; i++)
    {
        Node* temp = buckets[i];

        while (temp != nullptr)
        {
            Node* nextNode = temp->next;

            int index = temp->id % newCapacity;

            if (index < 0)
            {
                index += newCapacity;
            }

            temp->next = newBuckets[index];

            newBuckets[index] = temp;

            temp = nextNode;
        }
    }

    buckets.swap(newBuckets);

    capacity = newCapacity;
}

// Return total patients
int PatientHashTable::size() const
{
    return count;
}

// Return total buckets
int PatientHashTable::getCapacity() const
{
    return capacity;
}

// Calculate load factor
double PatientHashTable::loadFactor() const
{
    return static_cast<double>(count) / capacity;
}

// Check empty hash table
bool PatientHashTable::isEmpty() const
{
    return count == 0;
}

// Return bucket data for visualization
std::vector<std::vector<int>>
PatientHashTable::getBuckets() const
{
    std::vector<std::vector<int>> result(capacity);

    for (int i = 0; i < capacity; i++)
    {
        Node* temp = buckets[i];

        while (temp != nullptr)
        {
            result[i].push_back(temp->id);

            temp = temp->next;
        }
    }

    return result;
}

// Clear all hash table nodes
void PatientHashTable::clear()
{
    for (int i = 0; i < capacity; i++)
    {
        Node* temp = buckets[i];

        while (temp != nullptr)
        {
            Node* nextNode = temp->next;

            delete temp;

            temp = nextNode;
        }

        buckets[i] = nullptr;
    }

    count = 0;
}
