#pragma once
#include "Contact.h"
#include "ContactList.h"
#include "ContactBST.h"
#include "Stack.h" // Will assume Stack::push takes by-value or will need modification
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
using namespace std;

int ACTION_ADD = 1;
int ACTION_DELETE = 2;
int ACTION_UPDATE = 3;

struct Action {
    int type;
    Contact data;
    Contact extraData;
    Action() {
        type = 0; 
    }

    Action(int t, Contact c) {
        type = t;
        data = c; 
    }
    Action(int t, Contact oldC, Contact newC) {
        type = t;
        data = oldC;
        extraData = newC;
    }
};

class ContactManager {
private:
    ContactList list;
    ContactBST bst;
    Stack<Action> undoStack;
    bool isUndoing;

public:
    ContactManager();
    ~ContactManager();

    bool addContact(Contact c);
    bool deleteContact(string name);
    bool updateContact(string oldName, Contact newC);
    Contact* searchExact(string name); 
    void searchPrefix(string prefix);
    void displayAll();
    void displaySorted();
    bool undoLastAction();
    bool saveAll(string filename);
    bool loadAll(string filename);
};


ContactManager::ContactManager() {
    isUndoing = false;
}

ContactManager::~ContactManager() {
}

// Removed const from parameter as requested
bool ContactManager::addContact(Contact c) {
    if (list.searchExact(c.getName())) {
        return false;
    }
    list.addFront(c);
    bst.insert(c);
    if (!isUndoing) {
        // C2664 Fix: Create a named variable if Stack::push(T&) cannot take temporaries.
        // If Stack::push takes T (by value), this line is fine.
        Action action(ACTION_ADD, c);
        undoStack.push(action);
    }
    return true;
}

// Removed const from parameter as requested
bool ContactManager::deleteContact(string name) {
    Contact* found = list.searchExact(name);
    if (!found) return false;

    Contact snapshot = *found; // Take a snapshot before removal
    bool removedList = list.removeByName(name);

    if (removedList) {
        bst.remove(name);
        if (!isUndoing) {
           
            Action action(ACTION_DELETE, snapshot);
            undoStack.push(action);
        }
        return true;
    }
    return false;
}

bool ContactManager::updateContact(string oldName, Contact newC) {
    Contact* foundInList = list.searchExact(oldName);
    if (!foundInList) return false;

    Contact oldContact = *foundInList; // Snapshot of the old contact
    string newName = newC.getName();

    // Check for duplicate name if the name is changing
    if (newName != oldName && list.searchExact(newName)) {
        return false;
    }

    // Update both list and BST
    list.updateByName(oldName, newC);
    bst.remove(oldName); // Remove old entry
    bst.insert(newC);     // Insert new entry

    // Push undo action
    if (!isUndoing) {
       
        Action action(ACTION_UPDATE, oldContact, newC);
        undoStack.push(action);
    }
    return true;
}

Contact* ContactManager::searchExact(string name) {
    return list.searchExact(name);
}

void ContactManager::searchPrefix(string prefix) {
    list.searchPrefix(prefix);
}

void ContactManager::displayAll() {
    list.traverseAll();
}

void ContactManager::displaySorted() {
    bst.inOrder();
}

bool ContactManager::undoLastAction() {
    if (undoStack.isEmpty()) return false;

    Action* act = undoStack.peek();
    if (!act) return false;

    isUndoing = true;

    if (act->type == ACTION_ADD) {
        deleteContact(act->data.getName());
    }
    else if (act->type == ACTION_DELETE) {
        addContact(act->data);
    }
    else if (act->type == ACTION_UPDATE) {
        list.updateByName(act->extraData.getName(), act->data);
        bst.remove(act->extraData.getName());
        bst.insert(act->data);
    }

    isUndoing = false;
    undoStack.pop();
    return true;
}

bool ContactManager::saveAll(string filename) {
    return list.saveToFile(filename);
}

bool ContactManager::loadAll(string filename) {
   
    while (!undoStack.isEmpty()) {
        undoStack.pop();
    }

    if (!list.loadFromFile(filename))
        return false;

    return true;
}