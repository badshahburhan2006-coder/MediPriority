
#ifndef PATIENTQUEUE_H
#define PATIENTQUEUE_H

#include <vector>

class PatientQueue
{
private:

    struct Node
    {
        int patientId;
        Node* next;

        Node(int id)
        {
            patientId = id;
            next = nullptr;
        }
    };

    Node* front;
    Node* rear;
    int count;

public:

    PatientQueue();
    ~PatientQueue();

    PatientQueue(const PatientQueue&) = delete;

    PatientQueue& operator=(
        const PatientQueue&) = delete;

    bool enqueue(int patientId);

    int dequeue();

    int peek() const;

    bool remove(int patientId);

    bool contains(int patientId) const;

    bool isEmpty() const;

    int size() const;

    std::vector<int> getQueue() const;

    void clear();
};

#endif
