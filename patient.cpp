
#include "patient.h"

Patient::Patient()
{
    id = 0;
    name = "";
    age = 0;
    gender = "";
    disease = "";
    priority = 1;
    arrivalOrder = 0;
    status = "Waiting";
}

Patient::Patient(int id, std::string name, int age,
                 std::string gender, std::string disease,
                 int priority, int arrivalOrder)
{
    this->id = id;
    this->name = name;
    this->age = age;
    this->gender = gender;
    this->disease = disease;
    this->priority = priority;
    this->arrivalOrder = arrivalOrder;
    this->status = "Waiting";
}
