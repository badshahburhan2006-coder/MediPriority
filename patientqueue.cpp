
#include "patientqueue.h"
#include <stdexcept>

// Constructor
PatientQueue::PatientQueue()
{
    front = nullptr;
    rear = nullptr;
    count = 0;
}

// Destructor
PatientQueue::~PatientQueue()
{
    clear();
}

// Add patient at rear
bool PatientQueue::enqueue(int patientId)
{
    if (patientId <= 0 || contains(patientId))
    {
        return false;
    }

    Node* newNode = new Node(patientId);

    if (rear == nullptr)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    count++;

    return true;
}

// Remove patient from front
int PatientQueue::dequeue()
{
    if (isEmpty())
    {
        throw std::runtime_error("Queue is empty");
    }

    Node* temp = front;

    int id = temp->patientId;

    front = front->next;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete temp;

    count--;

    return id;
}

// View next patient
int PatientQueue::peek() const
{
    if (isEmpty())
    {
        throw std::runtime_error("Queue is empty");
    }

    return front->patientId;
}

// Search patient in queue
bool PatientQueue::contains(int patientId) const
{
    Node* temp = front;

    while (temp != nullptr)
    {
        if (temp->patientId == patientId)
        {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// Remove specific patient
bool PatientQueue::remove(int patientId)
{
    Node* temp = front;
    Node* prev = nullptr;

    while (temp != nullptr)
    {
        if (temp->patientId == patientId)
        {
            if (prev == nullptr)
            {
                front = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }

            if (temp == rear)
            {
                rear = prev;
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

// Check empty queue
bool PatientQueue::isEmpty() const
{
    return front == nullptr;
}

// Return total waiting patients
int PatientQueue::size() const
{
    return count;
}

// Return queue for visualization
std::vector<int> PatientQueue::getQueue() const
{
    std::vector<int> patients;

    Node* temp = front;

    while (temp != nullptr)
    {
        patients.push_back(temp->patientId);

        temp = temp->next;
    }

    return patients;
}

// Clear all queue nodes
void PatientQueue::clear()
{
    while (front != nullptr)
    {
        Node* temp = front;

        front = front->next;

        delete temp;
    }

    rear = nullptr;
    count = 0;
}
