
#ifndef ACTIONSTACK_H
#define ACTIONSTACK_H

#include "patient.h"
#include <string>
#include <vector>

// Types of actions
enum class ActionType
{
    Add,
    Update,
    Delete,
    CallPatient,
    CompleteTreatment
};

// Information about an action
struct Action
{
    ActionType type;

    Patient previousPatient;
    Patient updatedPatient;

    std::string description;
};

class ActionStack
{
private:

    struct Node
    {
        Action data;
        Node* next;

        Node(const Action& action)
        {
            data = action;
            next = nullptr;
        }
    };

    Node* top;
    int count;

public:

    ActionStack();
    ~ActionStack();

    ActionStack(const ActionStack&) = delete;

    ActionStack& operator=(
        const ActionStack&) = delete;

    void push(const Action& action);

    Action pop();

    Action peek() const;

    bool isEmpty() const;

    int size() const;

    std::vector<Action> getActions() const;

    void clear();
};

#endif
