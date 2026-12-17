#include <boost/multi_index_container.hpp>
#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/random_access_index.hpp>
#include <boost/multi_index/member.hpp>
#include <boost/bind.hpp>
#include <iostream>
#include <vector>
#include "Person.h"

using namespace boost::multi_index;
using namespace std;

typedef multi_index_container<Person, indexed_by<
    hashed_non_unique<member<Person, string, &Person::name> >,
    hashed_non_unique<member<Person, int, &Person::age> >
> > person_multi;

typedef person_multi::nth_index<0>::type name_type;
typedef person_multi::nth_index<1>::type age_type;

typedef multi_index_container<Person, indexed_by<
    ordered_non_unique<member<Person, string, &Person::name> >,
    ordered_non_unique<member<Person, int, &Person::age> >,
    random_access<>
> > person_multi_2;

typedef person_multi_2::nth_index<0>::type name_type2;
typedef person_multi_2::nth_index<1>::type age_type2;

void renameUla(Person &personObj) {
    personObj.name = "Urszula";
}

void renameAla(Person &personObj) {
    if (personObj.name == "Ala")
        personObj.name = "Alicja";
}

int main() {
    person_multi persons;
    persons.insert({"Ala", 40});
    persons.insert({"Piotr", 10});
    persons.insert({"Ola", 18});
    persons.insert({"Ala", 46});
    persons.insert({"Ula", 46});

    cout << "Liczba osob o imieniu Ala: " << persons.count("Ala") << endl;
    cout << "Liczba osob o imieniu Ala: " << persons.get<0>().count("Ala") << endl;

    age_type &ageIndex = persons.get<1>();
    cout << "Liczba osob z wiekiem 18 lat: " << ageIndex.count(18) << endl;

    for (name_type::iterator it = persons.get<0>().begin(); it != persons.get<0>().end(); ++it)
        it->show();

    for (age_type::iterator it = persons.get<1>().begin(); it != persons.get<1>().end(); ++it)
        it->show();

    auto &ageIndexAuto = persons.get<1>();
    auto foundAgeIt = ageIndexAuto.find(46);
    cout << "Znaleziona osoba, ktora ma 46 lat " << foundAgeIt->name << endl;

    auto &nameIndex = persons.get<0>();
    auto ulaIt = nameIndex.find("Ula");
    if (ulaIt != nameIndex.end())
        nameIndex.modify(ulaIt, boost::bind(renameUla, _1));

    cout << "Przed modyfikacja: " << endl;
    vector<name_type::iterator> iteratorsList;
    for (name_type::iterator it = persons.get<0>().begin(); it != persons.get<0>().end(); ++it) {
        it->show();
        iteratorsList.push_back(it);
    }

    for (size_t i = 0; i < iteratorsList.size(); i++)
        nameIndex.modify(iteratorsList[i], boost::bind(renameAla, _1));

    cout << "Po modyfikacji" << endl;
    for (name_type::iterator it = persons.get<0>().begin(); it != persons.get<0>().end(); ++it)
        it->show();

    person_multi_2 persons2;
    persons2.get<2>().push_back({"Ala", 40});
    persons2.get<2>().push_back({"Ala", 45});
    persons2.get<2>().push_back({"Piotr", 10});
    persons2.get<2>().push_back({"Ola", 18});

    cout << "przedzial od Ala do Piotr - wersja 1" << endl;
    auto &nameIndex2 = persons2.get<0>();
    auto rangeStart = nameIndex2.equal_range("Ala");
    auto rangeEnd = nameIndex2.equal_range("Piotr");
    for (auto it = rangeStart.first; it != rangeEnd.second; ++it)
        it->show();

    cout << "przedzial od Ala do Piotr - wersja 2" << endl;
    auto lowerIt = nameIndex2.lower_bound("Ala");
    auto upperIt = nameIndex2.upper_bound("Piotr");
    for (auto it = lowerIt; it != upperIt; ++it)
        it->show();

    auto &randIndex = persons2.get<2>();
    cout << randIndex[0].name << endl;

    return 0;
}
