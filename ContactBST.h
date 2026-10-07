#pragma once
#include "Contact.h"
#include <iostream>
using namespace std;

class ContactBST {
private:
    struct Node {
        Contact data;
        Node* left;
        Node* right;
        Node(const Contact& c) {
            data = c;
            left = nullptr;
            right = nullptr;
        }

    };
    Node* root;

    Node* insertRec(Node* node, const Contact& c);
    Node* findMin(Node* node);
    Node* removeRec(Node* node, const string& name);
    Contact* searchRec(Node* node, const string& name);
    void inOrderRec(Node* node);
    void preOrderRec(Node* node);
    void postOrderRec(Node* node);
    void destroyRec(Node* node);

public:
    ContactBST();
    ~ContactBST();
    void insert(const Contact& c);
    void remove(const string& name);
    Contact* search(const string& name);
    void inOrder();
    void preOrder();
    void postOrder();
};

ContactBST::ContactBST() : root(nullptr) {}

ContactBST::~ContactBST() {
    destroyRec(root);
}

ContactBST::Node* ContactBST::insertRec(Node* node, const Contact& c) {
    if (node == nullptr)
        return new Node(c);
    if (c.getName() < node->data.getName())
        node->left = insertRec(node->left, c);
    else if (c.getName() > node->data.getName())
        node->right = insertRec(node->right, c);
    return node;
}

void ContactBST::insert(const Contact& c) {
    root = insertRec(root, c);
}

ContactBST::Node* ContactBST::findMin(Node* node) {
    while (node != nullptr && node->left != nullptr)
        node = node->left;
    return node;
}

ContactBST::Node* ContactBST::removeRec(Node* node, const string& name) {
    if (node == nullptr)
        return nullptr;
    if (name < node->data.getName()) {
        node->left = removeRec(node->left, name);
    }
    else if (name > node->data.getName()) {
        node->right = removeRec(node->right, name);
    }
    else {
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        Node* succ = findMin(node->right);
        node->data = succ->data;
        node->right = removeRec(node->right, succ->data.getName());
    }
    return node;
}

void ContactBST::remove(const string& name) {
    root = removeRec(root, name);
}

Contact* ContactBST::searchRec(Node* node, const string& name) {
    if (!node)
        return nullptr;
    if (name == node->data.getName())
        return &node->data;
    if (name < node->data.getName())
        return searchRec(node->left, name);
    else
        return searchRec(node->right, name);
}

Contact* ContactBST::search(const string& name) {
    return searchRec(root, name);
}

void ContactBST::inOrderRec(Node* node) {
    if (node == nullptr) return;
    inOrderRec(node->left);
    node->data.print();
    inOrderRec(node->right);
}

void ContactBST::preOrderRec(Node* node) {
    if (node == nullptr)
        return;
    node->data.print();
    preOrderRec(node->left);
    preOrderRec(node->right);
}

void ContactBST::postOrderRec(Node* node) {
    if (node == nullptr)
        return;
    postOrderRec(node->left);
    postOrderRec(node->right);
    node->data.print();
}

void ContactBST::inOrder() {
    if (root == nullptr) {
        cout << "BST is empty.\n";
        return;
    }
    inOrderRec(root);
}

void ContactBST::preOrder() {
    if (root == nullptr) {
        cout << "BST is empty.\n";
        return;
    }
    preOrderRec(root);
}

void ContactBST::postOrder() {
    if (root == nullptr) {
        cout << "BST is empty.\n";
        return;
    }
    postOrderRec(root);
}

void ContactBST::destroyRec(Node* node) {
    if (node == nullptr)
        return;
    destroyRec(node->left);
    destroyRec(node->right);
    delete node;
}
