
#ifndef PATIENTSORTER_H
#define PATIENTSORTER_H

#include "patient.h"
#include <vector>

enum class SortField
{
    ID,
    Name,
    Age,
    Priority,
    ArrivalOrder
};

class PatientSorter
{
private:

    static bool compare(
        const Patient& a,
        const Patient& b,
        SortField field,
        bool ascending);

    static void merge(
        std::vector<Patient>& patients,
        int left,
        int mid,
        int right,
        SortField field,
        bool ascending);

    static void mergeSort(
        std::vector<Patient>& patients,
        int left,
        int right,
        SortField field,
        bool ascending);

public:

    static std::vector<Patient> sort(
        const std::vector<Patient>& patients,
        SortField field,
        bool ascending = true);
};

#endif
