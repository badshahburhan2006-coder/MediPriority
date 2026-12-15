
#include "actionstack.h"
#include <stdexcept>

// Constructor
ActionStack::ActionStack()
{
    top = nullptr;
    count = 0;
}

// Destructor
ActionStack::~ActionStack()
{
    clear();
}

// Push new action onto stack
void ActionStack::push(const Action& action)
{
    Node* newNode = new Node(action);

    newNode->next = top;

    top = newNode;

    count++;
}

// Remove and return latest action
Action ActionStack::pop()
{
    if (isEmpty())
    {
        throw std::runtime_error("Stack is empty");
    }

    Node* temp = top;

    Action action = temp->data;

    top = top->next;

    delete temp;

    count--;

    return action;
}

// View latest action
Action ActionStack::peek() const
{
    if (isEmpty())
    {
        throw std::runtime_error("Stack is empty");
    }

    return top->data;
}

// Check whether stack is empty
bool ActionStack::isEmpty() const
{
    return top == nullptr;
}

// Return total saved actions
int ActionStack::size() const
{
    return count;
}

// Return actions for dashboard visualization
std::vector<Action> ActionStack::getActions() const
{
    std::vector<Action> actions;

    Node* temp = top;

    while (temp != nullptr)
    {
        actions.push_back(temp->data);

        temp = temp->next;
    }

    return actions;
}

// Clear complete stack
void ActionStack::clear()
{
    while (top != nullptr)
    {
        Node* temp = top;

        top = top->next;

        delete temp;
    }

    count = 0;
}
