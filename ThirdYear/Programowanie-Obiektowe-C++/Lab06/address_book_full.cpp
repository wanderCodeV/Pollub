#include <boost/multi_index_container.hpp>
#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/bind/bind.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include "Contact.h"

using namespace std;
using namespace boost::multi_index;
using namespace boost::placeholders;

typedef multi_index_container<Contact, indexed_by<
    hashed_unique<member<Contact, string, &Contact::phone> >,
    ordered_non_unique<member<Contact, string, &Contact::street> >,
    ordered_non_unique<member<Contact, int, &Contact::age> >,
    hashed_non_unique<member<Contact, string, &Contact::surname> >
> > ContactsContainer;

void updateStreet(Contact &contactObj, const string &newStreet) {
    contactObj.street = newStreet;
}

class Contacts {
private:
    ContactsContainer book;

public:
    bool addContact(const Contact &contactObj);

    bool removeByPhone(const string &phoneNumber);

    void findByStreet(const string &streetName) const;

    void findByAgeRange(int minAge, int maxAge) const;

    void findByPhone(const string &phoneNumber) const;

    void changeStreet(const string &oldStreet, const string &newStreet);

    size_t countAdults() const;

    size_t countUniqueSurnames() const;

    void printAll() const;
};

bool Contacts::addContact(const Contact &contactObj) {
    auto result = book.insert(contactObj);
    return result.second;
}

bool Contacts::removeByPhone(const string &phoneNumber) {
    auto &phoneIndex = book.get<0>();
    auto it = phoneIndex.find(phoneNumber);
    if (it == phoneIndex.end())
        return false;
    phoneIndex.erase(it);
    return true;
}

void Contacts::findByStreet(const string &streetName) const {
    auto &streetIndex = book.get<1>();
    auto range = streetIndex.equal_range(streetName);
    for (auto it = range.first; it != range.second; ++it)
        it->print();
}

void Contacts::findByAgeRange(int minAge, int maxAge) const {
    auto &ageIndex = book.get<2>();
    auto lowerIt = ageIndex.lower_bound(minAge);
    auto upperIt = ageIndex.upper_bound(maxAge);
    for (auto it = lowerIt; it != upperIt; ++it)
        it->print();
}

void Contacts::findByPhone(const string &phoneNumber) const {
    auto &phoneIndex = book.get<0>();
    auto it = phoneIndex.find(phoneNumber);
    if (it != phoneIndex.end())
        it->print();
    else
        cout << "Contact not found" << endl;
}

void Contacts::changeStreet(const string &oldStreet, const string &newStreet) {
    auto &streetIndex = book.get<1>();
    auto range = streetIndex.equal_range(oldStreet);
    vector<ContactsContainer::nth_index < 1>::type::iterator > iterators;
    for (auto it = range.first; it != range.second; ++it)
        iterators.push_back(it);
    for (size_t i = 0; i < iterators.size(); ++i)
        streetIndex.modify(iterators[i], boost::bind(updateStreet, _1, newStreet));
}

size_t Contacts::countAdults() const {
    auto &ageIndex = book.get<2>();
    auto adultStart = ageIndex.lower_bound(18);
    size_t count = 0;
    for (auto it = adultStart; it != ageIndex.end(); ++it)
        ++count;
    return count;
}

size_t Contacts::countUniqueSurnames() const {
    auto &surnameIndex = book.get<3>();
    set<string> uniqueSurnames;
    for (auto it = surnameIndex.begin(); it != surnameIndex.end(); ++it)
        uniqueSurnames.insert(it->surname);
    return uniqueSurnames.size();
}

void Contacts::printAll() const {
    auto &phoneIndex = book.get<0>();
    for (auto it = phoneIndex.begin(); it != phoneIndex.end(); ++it)
        it->print();
}

int main() {
    Contacts addressBook;

    addressBook.addContact({"Jan", "Kowalski", 30, "500100100", "Dluga"});
    addressBook.addContact({"Anna", "Nowak", 16, "500100200", "Dluga"});
    addressBook.addContact({"Piotr", "Kowalski", 25, "500100300", "Krotka"});
    addressBook.addContact({"Ewa", "Zielinska", 42, "500100400", "Polna"});
    bool duplicateAdded = addressBook.addContact({"Marek", "Wisniewski", 19, "500100100", "Polna"});
    cout << "Duplicate phone added: " << duplicateAdded << endl;

    cout << "All contacts:" << endl;
    addressBook.printAll();

    cout << "Street Dluga:" << endl;
    addressBook.findByStreet("Dluga");

    cout << "Age between 18 and 35:" << endl;
    addressBook.findByAgeRange(18, 35);

    cout << "Find by phone 500100300:" << endl;
    addressBook.findByPhone("500100300");

    addressBook.changeStreet("Dluga", "Szeroka");
    cout << "Street Szeroka after change:" << endl;
    addressBook.findByStreet("Szeroka");

    addressBook.removeByPhone("500100200");
    cout << "Adults count: " << addressBook.countAdults() << endl;
    cout << "Unique surnames count: " << addressBook.countUniqueSurnames() << endl;

    cout << "Final contacts:" << endl;
    addressBook.printAll();

    return 0;
}
