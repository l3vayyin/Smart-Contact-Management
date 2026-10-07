#include <iostream>
#include <string>
#include <sstream>
#include <conio.h> 
#include "ContactManager.h"
using namespace std;

void printMenu();
string readNonEmpty(const string& prompt);
Contact readContactDetails();

using namespace std;

void printMenu() {
    cout << "\n===================== Smart Contact Management =====================\n"
        << "|                   [1] Add Contact                                |\n"
        << "|                   [2] Delete Contact                             |\n"
        << "|                   [3] Update Contact                             |\n"
        << "|                   [4] Search Exact                               |\n"
        << "|                   [5] Search Prefix                              |\n"
        << "|                   [6] Display All (Unsorted)                     |\n"
        << "|                   [7] Display All (Sorted by Name)               |\n"
        << "|                   [8] Undo Last Action                           |\n"
        << "|                   [9] Save to File                               |\n"
        << "|                   [10] Load from File                            |\n"
        << "|                   [0] Exit                                       |\n"
        << " ==================================================================\n"
        << endl
        << "Enter choice: ";
}

string readNonEmpty(const string& prompt) {
    string s;
    do {
        cout << prompt;
        getline(cin, s);
    } while (s.empty());
    return s;
}


Contact readContactDetails() {
    string name = readNonEmpty("Enter name: ");
    string phone = readNonEmpty("Enter phone: ");
    string email = readNonEmpty("Enter email: ");
    return Contact(name, phone, email);
}

int main() {
    ContactManager manager;
    int choice = -1;

    while (choice != 0) {
        printMenu();
        string line;
        getline(cin, line);
        stringstream ss(line);
        ss >> choice;

        if (ss.fail() || !ss.eof()) {
            cout << "Invalid input. Please enter a number.\n";
            choice = -1;
        }
        else {

            switch (choice) {
            case 1: {
                Contact c = readContactDetails();
                if (manager.addContact(c))
                    cout << "Contact added.\n";
                else
                    cout << "Contact already exists.\n";
                break;
            }
            case 2: {
                string name = readNonEmpty("Enter full name to delete: ");
                if (manager.deleteContact(name))
                    cout << "Contact deleted.\n";
                else
                    cout << "No such contact.\n";
                break;
            }
            case 3: {
                string oldName = readNonEmpty("Enter full name to update: ");
                Contact* existing = manager.searchExact(oldName);
                if (!existing) {
                    cout << "No such contact.\n";
                }
                else {
                    Contact newC = readContactDetails();
                    if (manager.updateContact(oldName, newC))
                        cout << "Contact updated.\n";
                    else
                        cout << "Update failed (duplicate name?).\n";
                }
                break;
            }
            case 4: {
                string name = readNonEmpty("Enter full name to search: ");
                Contact* c = manager.searchExact(name);
                if (c) c->print();
                else cout << "No such contact.\n";
                break;
            }
            case 5: {
                string prefix = readNonEmpty("Enter name prefix: ");
                manager.searchPrefix(prefix);
                break;
            }
            case 6: {
                cout << "All contacts (unsorted):\n";
                manager.displayAll();
                break;
            }
            case 7: {
                cout << "All contacts (sorted by name):\n";
                manager.displaySorted();
                break;
            }
            case 8: {
                if (manager.undoLastAction())
                    cout << "Undo successful.\n";
                else
                    cout << "Nothing to undo.\n";
                break;
            }
            case 9: {
                string filename = readNonEmpty("Enter filename to save: ");
                if (manager.saveAll(filename))
                    cout << "Saved to " << filename << ".\n";
                else
                    cout << "Error saving file.\n";
                break;
            }
            case 10: {
                string filename = readNonEmpty("Enter filename to load: ");
                if (manager.loadAll(filename))
                    cout << "Loaded from " << filename << ".\n";
                else
                    cout << "Error loading file.\n";
                break;
            }
            case 0:
                cout << "Exiting. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }

            if (choice != 0) {
                cout << "\nPress Enter to continue or Esc to exit..." << endl;
                int key = _getch();

                if (key == 13) {
                    system("cls");
                }
                else if (key == 27) {
                    cout << "Exiting. Goodbye!\n";
                    choice = 0;
                }
                else {

                    system("cls");
                }
            }

        }
    }
    return 0;
}

