//
// Created by mariy on 03.12.2026.
//

#ifndef LAB6_CONTACT_H
#define LAB6_CONTACT_H
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>

using namespace std;

class Contact {
public:
    string name;
    string surname;
    int age;
    string phone;
    string street;

    void print() const;
};

void Contact::print() const {
    cout << setw(15) << name + " " + surname << " | " << age << " | " << phone << " | " << street << endl;
}
#endif //LAB6_CONTACT_H
