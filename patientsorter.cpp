
#include "patientsorter.h"
#include <algorithm>
#include <cctype>

// Convert name to lowercase
static std::string lowercase(std::string text)
{
    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c)
        {
            return std::tolower(c);
        });

    return text;
}

// Compare two patients
bool PatientSorter::compare(
    const Patient& a,
    const Patient& b,
    SortField field,
    bool ascending)
{
    int result = 0;

    switch (field)
    {
    case SortField::ID:

        result = (a.id > b.id)
                 - (a.id < b.id);

        break;

    case SortField::Name:

        result = lowercase(a.name).compare(
            lowercase(b.name));

        break;

    case SortField::Age:

        result = (a.age > b.age)
                 - (a.age < b.age);

        break;

    case SortField::Priority:

        result = (a.priority > b.priority)
                 - (a.priority < b.priority);

        break;

    case SortField::ArrivalOrder:

        result = (a.arrivalOrder > b.arrivalOrder)
                 - (a.arrivalOrder < b.arrivalOrder);

        break;
    }

    if (ascending)
    {
        return result <= 0;
    }

    return result >= 0;
}

// Merge two sorted halves
void PatientSorter::merge(
    std::vector<Patient>& patients,
    int left,
    int mid,
    int right,
    SortField field,
    bool ascending)
{
    std::vector<Patient> leftArray(
        patients.begin() + left,
        patients.begin() + mid + 1);

    std::vector<Patient> rightArray(
        patients.begin() + mid + 1,
        patients.begin() + right + 1);

    int i = 0;
    int j = 0;
    int k = left;

    int leftSize =
        static_cast<int>(leftArray.size());

    int rightSize =
        static_cast<int>(rightArray.size());

    while (i < leftSize && j < rightSize)
    {
        if (compare(
                leftArray[i],
                rightArray[j],
                field,
                ascending))
        {
            patients[k] = leftArray[i];
            i++;
        }
        else
        {
            patients[k] = rightArray[j];
            j++;
        }

        k++;
    }

    // Copy remaining left elements
    while (i < leftSize)
    {
        patients[k] = leftArray[i];

        i++;
        k++;
    }

    // Copy remaining right elements
    while (j < rightSize)
    {
        patients[k] = rightArray[j];

        j++;
        k++;
    }
}

// Recursive Merge Sort
void PatientSorter::mergeSort(
    std::vector<Patient>& patients,
    int left,
    int right,
    SortField field,
    bool ascending)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(
        patients,
        left,
        mid,
        field,
        ascending);

    mergeSort(
        patients,
        mid + 1,
        right,
        field,
        ascending);

    merge(
        patients,
        left,
        mid,
        right,
        field,
        ascending);
}

// Public sorting function
std::vector<Patient> PatientSorter::sort(
    const std::vector<Patient>& patients,
    SortField field,
    bool ascending)
{
    std::vector<Patient> sortedPatients = patients;

    if (sortedPatients.size() > 1)
    {
        mergeSort(
            sortedPatients,
            0,
            static_cast<int>(
                sortedPatients.size()) - 1,
            field,
            ascending);
    }

    return sortedPatients;
}
