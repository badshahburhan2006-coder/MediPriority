
#include "patientbst.h"
#include <algorithm>

// Constructor
PatientBST::PatientBST()
{
    root = nullptr;
    count = 0;
}

// Destructor
PatientBST::~PatientBST()
{
    clear();
}

// Recursive insertion
PatientBST::Node* PatientBST::insertNode(
    Node* node, int id)
{
    if (node == nullptr)
    {
        return new Node(id);
    }

    if (id < node->patientId)
    {
        node->left = insertNode(node->left, id);
    }
    else if (id > node->patientId)
    {
        node->right = insertNode(node->right, id);
    }

    return node;
}

// Public insertion
bool PatientBST::insert(int id)
{
    if (id <= 0 || search(id))
    {
        return false;
    }

    root = insertNode(root, id);

    count++;

    return true;
}

// Recursive searching
bool PatientBST::searchNode(
    Node* node, int id) const
{
    if (node == nullptr)
    {
        return false;
    }

    if (id == node->patientId)
    {
        return true;
    }

    if (id < node->patientId)
    {
        return searchNode(node->left, id);
    }

    return searchNode(node->right, id);
}

// Public search
bool PatientBST::search(int id) const
{
    return searchNode(root, id);
}

// Find smallest node
PatientBST::Node* PatientBST::findMin(
    Node* node) const
{
    while (node != nullptr &&
           node->left != nullptr)
    {
        node = node->left;
    }

    return node;
}

// Recursive deletion
PatientBST::Node* PatientBST::removeNode(
    Node* node, int id)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (id < node->patientId)
    {
        node->left = removeNode(node->left, id);
    }
    else if (id > node->patientId)
    {
        node->right = removeNode(node->right, id);
    }
    else
    {
        // No left child
        if (node->left == nullptr)
        {
            Node* temp = node->right;

            delete node;

            return temp;
        }

        // No right child
        if (node->right == nullptr)
        {
            Node* temp = node->left;

            delete node;

            return temp;
        }

        // Node has two children
        Node* successor = findMin(node->right);

        node->patientId = successor->patientId;

        node->right = removeNode(
            node->right,
            successor->patientId);
    }

    return node;
}

// Public deletion
bool PatientBST::remove(int id)
{
    if (!search(id))
    {
        return false;
    }

    root = removeNode(root, id);

    count--;

    return true;
}

// Inorder: Left, Root, Right
void PatientBST::inorderTraversal(
    Node* node,
    std::vector<int>& result) const
{
    if (node == nullptr)
    {
        return;
    }

    inorderTraversal(node->left, result);

    result.push_back(node->patientId);

    inorderTraversal(node->right, result);
}

// Preorder: Root, Left, Right
void PatientBST::preorderTraversal(
    Node* node,
    std::vector<int>& result) const
{
    if (node == nullptr)
    {
        return;
    }

    result.push_back(node->patientId);

    preorderTraversal(node->left, result);

    preorderTraversal(node->right, result);
}

// Postorder: Left, Right, Root
void PatientBST::postorderTraversal(
    Node* node,
    std::vector<int>& result) const
{
    if (node == nullptr)
    {
        return;
    }

    postorderTraversal(node->left, result);

    postorderTraversal(node->right, result);

    result.push_back(node->patientId);
}

// Return inorder result
std::vector<int> PatientBST::inorder() const
{
    std::vector<int> result;

    inorderTraversal(root, result);

    return result;
}

// Return preorder result
std::vector<int> PatientBST::preorder() const
{
    std::vector<int> result;

    preorderTraversal(root, result);

    return result;
}

// Return postorder result
std::vector<int> PatientBST::postorder() const
{
    std::vector<int> result;

    postorderTraversal(root, result);

    return result;
}

// Calculate tree height
int PatientBST::calculateHeight(Node* node) const
{
    if (node == nullptr)
    {
        return 0;
    }

    return 1 + std::max(
               calculateHeight(node->left),
               calculateHeight(node->right));
}

// Return tree height
int PatientBST::height() const
{
    return calculateHeight(root);
}

// Return total nodes
int PatientBST::size() const
{
    return count;
}

// Check empty tree
bool PatientBST::isEmpty() const
{
    return root == nullptr;
}

// Recursively delete all nodes
void PatientBST::clearTree(Node* node)
{
    if (node == nullptr)
    {
        return;
    }

    clearTree(node->left);

    clearTree(node->right);

    delete node;
}

// Clear complete tree
void PatientBST::clear()
{
    clearTree(root);

    root = nullptr;

    count = 0;
}
