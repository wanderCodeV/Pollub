#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

using namespace std;

class Person {
public:
    string name;
    int age;
    void show() const;
};

void Person::show() const {
    cout << "name: " << name << " age: " << age << endl;
}

#endif