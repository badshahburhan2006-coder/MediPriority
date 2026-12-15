
#ifndef PATIENTBST_H
#define PATIENTBST_H

#include <vector>

class PatientBST
{
private:

    struct Node
    {
        int patientId;

        Node* left;
        Node* right;

        Node(int id)
        {
            patientId = id;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int count;

    Node* insertNode(Node* node, int id);

    Node* removeNode(Node* node, int id);

    Node* findMin(Node* node) const;

    bool searchNode(Node* node, int id) const;

    void inorderTraversal(
        Node* node,
        std::vector<int>& result) const;

    void preorderTraversal(
        Node* node,
        std::vector<int>& result) const;

    void postorderTraversal(
        Node* node,
        std::vector<int>& result) const;

    int calculateHeight(Node* node) const;

    void clearTree(Node* node);

public:

    PatientBST();

    ~PatientBST();

    PatientBST(const PatientBST&) = delete;

    PatientBST& operator=(
        const PatientBST&) = delete;

    bool insert(int id);

    bool remove(int id);

    bool search(int id) const;

    std::vector<int> inorder() const;

    std::vector<int> preorder() const;

    std::vector<int> postorder() const;

    int height() const;

    int size() const;

    bool isEmpty() const;

    void clear();
};

#endif
