
#include "maxheap.h"
#include <utility>
#include <stdexcept>

MaxHeap::MaxHeap()
{
}

// Compare two patients
bool MaxHeap::higherPriority(const Patient& a,
                             const Patient& b) const
{
    if (a.priority != b.priority)
    {
        return a.priority > b.priority;
    }

    return a.arrivalOrder < b.arrivalOrder;
}

// Move patient upward
void MaxHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (higherPriority(heap[index], heap[parent]))
        {
            std::swap(heap[index], heap[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

// Move patient downward
void MaxHeap::heapifyDown(int index)
{
    int n = static_cast<int>(heap.size());

    while (true)
    {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < n &&
            higherPriority(heap[left], heap[largest]))
        {
            largest = left;
        }

        if (right < n &&
            higherPriority(heap[right], heap[largest]))
        {
            largest = right;
        }

        if (largest == index)
        {
            break;
        }

        std::swap(heap[index], heap[largest]);
        index = largest;
    }
}

// Insert new patient
void MaxHeap::insert(const Patient& patient)
{
    heap.push_back(patient);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

// Remove highest priority patient
Patient MaxHeap::extractMax()
{
    if (isEmpty())
    {
        throw std::runtime_error("Heap is empty");
    }

    Patient highest = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    if (!isEmpty())
    {
        heapifyDown(0);
    }

    return highest;
}

// View highest priority patient
Patient MaxHeap::peek() const
{
    if (isEmpty())
    {
        throw std::runtime_error("Heap is empty");
    }

    return heap[0];
}

// Check whether heap is empty
bool MaxHeap::isEmpty() const
{
    return heap.empty();
}

// Return total patients
int MaxHeap::size() const
{
    return static_cast<int>(heap.size());
}

// Return heap for visualization
std::vector<Patient> MaxHeap::getHeap() const
{
    return heap;
}
