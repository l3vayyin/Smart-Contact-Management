#pragma once
#include "Contact.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

class ContactList {
private:
    struct Node {
        Contact data;
        Node* next;
        Node(const Contact& c) {
            data = c;
            next = nullptr;
        }

    };
    Node* head;

public:
    ContactList();
    ~ContactList();

    bool isEmpty() const;
    void addFront(const Contact& c);
    bool removeByName(const string& name);
    bool updateByName(const string& oldName, const Contact& newC);
    Contact* searchExact(const string& name);
    void searchPrefix(const string& prefix);
    void traverseAll();

    bool saveToFile(const string& filename);
    bool loadFromFile(const string& filename);
};





ContactList::ContactList() {
    head = nullptr;
}

ContactList::~ContactList() {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

bool ContactList::isEmpty() const {
    return head == nullptr;
}

void ContactList::addFront(const Contact& c) {
    Node* node = new Node(c);
    node->next = head;
    head = node;
}

bool ContactList::removeByName(const string& name) {
    Node* curr = head;
    Node* prev = nullptr;
    while (curr) {
        if (curr->data.getName() == name) {
            if (prev) prev->next = curr->next;
            else head = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

bool ContactList::updateByName(const string& oldName, const Contact& newC) {
    Node* curr = head;
    while (curr) {
        if (curr->data.getName() == oldName) {
            curr->data = newC;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

Contact* ContactList::searchExact(const string& name) {
    Node* curr = head;
    while (curr) {
        if (curr->data.getName() == name) {
            return &curr->data;
        }
        curr = curr->next;
    }
    return nullptr;
}

void ContactList::searchPrefix(const string& prefix) {
    bool found = false;
    Node* curr = head;
    while (curr) {
        const string& nm = curr->data.getName();
        if (nm.size() >= prefix.size() && nm.substr(0, prefix.size()) == prefix) {
            curr->data.print();
            found = true;
        }
        curr = curr->next;
    }
    if (!found) {
        cout << "No matches for prefix \"" << prefix << "\".\n";
    }
}

void ContactList::traverseAll() {
    if (!head) {
        cout << "No contacts.\n";
        return;
    }
    Node* curr = head;
    while (curr) {
        curr->data.print();
        curr = curr->next;
    }
}

bool ContactList::saveToFile(const string& filename) {
    ofstream ofs(filename);
    if (!ofs.is_open()) return false;
    Node* curr = head;
    while (curr) {
        ofs << curr->data.getName() << ","
            << curr->data.getPhone() << ","
            << curr->data.getEmail() << "\n";
        curr = curr->next;
    }
    ofs.close();
    return true;
}

bool ContactList::loadFromFile(const string& filename) {
    ifstream ifs(filename);
    if (!ifs.is_open())
        return false;

    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
    string line;
    while (getline(ifs, line)) {
        stringstream ss(line);
        string name, phone, email;
        if (!getline(ss, name, ',')) continue;
        if (!getline(ss, phone, ',')) continue;
        if (!getline(ss, email, ',')) continue;
        addFront(Contact(name, phone, email));
    }
    ifs.close();
    return true;
}
