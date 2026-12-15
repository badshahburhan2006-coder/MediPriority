
#ifndef PATIENT_H
#define PATIENT_H

#include <string>

class Patient
{
public:
    int id;
    std::string name;
    int age;
    std::string gender;
    std::string disease;
    int priority;
    int arrivalOrder;
    std::string status;

    Patient();

    Patient(int id,
            std::string name,
            int age,
            std::string gender,
            std::string disease,
            int priority,
            int arrivalOrder);
};

#endif
