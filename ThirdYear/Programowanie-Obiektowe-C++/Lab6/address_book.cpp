#include <boost/multi_index_container.hpp>
#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/multi_index/tag.hpp>
#include <iostream>
#include <string>
#include "Contact.h"

using namespace std;
using namespace boost::multi_index;

struct by_phone {
};

struct by_surname {
};

struct by_age {
};

typedef multi_index_container<
    Contact,
    indexed_by<
        hashed_unique<
            tag<by_phone>,
            member<Contact, string, &Contact::phone>
        >,
        ordered_non_unique<
            tag<by_surname>,
            member<Contact, string, &Contact::surname>
        >,
        hashed_non_unique<
            tag<by_age>,
            member<Contact, int, &Contact::age>
        >
    > > HashedPhoneBook;

typedef multi_index_container<Contact, indexed_by<
    ordered_unique<
        tag<by_phone>,
        member<Contact, string, &Contact::phone>
    >,
    ordered_non_unique<
        tag<by_surname>,
        member<Contact, string, &Contact::surname>
    >,
    ordered_non_unique<
        tag<by_age>,
        member<Contact, int, &Contact::age>
    >
> > OrderedPhoneBook;

class Contacts {
private:
    HashedPhoneBook contacts;

    template<typename Tag>
    void print() const {
        const auto &idx = contacts.get<Tag>();
        for_each(idx.begin(), idx.end(), [](const Contact &item) {
            item.print();
        });
        // for (Contact it: contacts.get<Tag>()) {
        //     it.print();
        // }
        // for (auto it = contacts.get<Tag>().begin(); it != contacts.get<Tag>().end(); ++it)
        //     it->print();
    }

public:
    bool addContact(const Contact &newContact) {
        auto insertResult = contacts.insert(newContact);
        return insertResult.second;
    }

    void printByPhone() const {
        print<by_phone>();
    }

    void printBySurname() const {
        print<by_surname>();
    }

    void printByAge() const {
        print<by_age>();
    }
};

int main() {
    Contacts phoneBook;

    cout << phoneBook.addContact({"Jan", "Kowalski", 30, "500100200", "Dluga"});
    cout << phoneBook.addContact({"Anna", "Nowak", 25, "500100300", "Krotka"});
    cout << phoneBook.addContact({"Piotr", "Kowalski", 40, "500100200", "Polna"});

    cout << "\nBy surname:" << endl;
    phoneBook.printBySurname();

    cout << "By age:" << endl;
    phoneBook.printByAge();

    OrderedPhoneBook orderedBook;
    orderedBook.insert({"Jan", "Kowalski", 30, "500100200", "Dluga"});
    orderedBook.insert({"Anna", "Nowak", 25, "500100300", "Krotka"});

    cout << "Ordered by phone:" << endl;
    for (auto it = orderedBook.get<by_phone>().begin(); it != orderedBook.get<by_phone>().end(); ++it)
        it->print();

    return 0;
}
