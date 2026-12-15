
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "patient.h"
#include <vector>

class MaxHeap
{
private:
    std::vector<Patient> heap;

    bool higherPriority(const Patient& a,
                        const Patient& b) const;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap();

    void insert(const Patient& patient);
    Patient extractMax();
    Patient peek() const;

    bool isEmpty() const;
    int size() const;

    std::vector<Patient> getHeap() const;
};

#endif
