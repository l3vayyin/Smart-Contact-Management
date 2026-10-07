#pragma once
#include <string>
#include <iostream>
using namespace std;

class Contact {
private:
    string name;
    string phone;
    string email;

public:
    Contact();
    Contact(const string& n, const string& p, const string& e);
    ~Contact();

    string getName() const;
    string getPhone() const;
    string getEmail() const;

    void setName(const string& n);
    void setPhone(const string& p);
    void setEmail(const string& e);

    void print() const;
};

Contact::Contact() : name(""), phone(""), email("") {}

Contact::Contact(const string& n, const string& p, const string& e)
    : name(n), phone(p), email(e) {}

Contact::~Contact() = default;

string Contact::getName() const {
    return name;
}

string Contact::getPhone() const {
    return phone;
}

string Contact::getEmail() const {
    return email;
}

void Contact::setName(const string& n) {
    name = n;
}

void Contact::setPhone(const string& p) {
    phone = p;
}

void Contact::setEmail(const string& e) {
    email = e;
}

void Contact::print() const {
    cout << "Name: " << name << endl
        << "Phone: " << phone << endl
        << "Email: " << email << "\n";
}
