#include <iostream>
#include <map>

using namespace std;

class Grupa {
private:
    map<int, pair<string, string>> Studenci;
public:
    Grupa() {}
    void addStudent(const int ni, const string imie, const string nazwisko) {
        Studenci.insert({ni, {imie, nazwisko}});
    }

    void SzukajPoIndeksie(const int ni) const {
        cout << "Szukam po indeksu: " << ni << endl;
        map<int, pair<string, string>>::const_iterator it = Studenci.find(ni);
        if (it != Studenci.end())
            cout << it->first << ": " << it->second.first << ", " << it->second.second << endl;
        else
            cout << "Nie znaleziono" << endl;
    }
    void SzukajPoNazwisku(const string nw) const {
        cout << "Szukam po nazwisku: " << nw << endl;
        bool find = false;
        for (auto st: Studenci) {
            if (st.second.second == nw) {
                find = true;
                cout << st.first << ": " << st.second.first << " " << st.second.second << endl;
            }
        }
        if (!find) {
            cout << "Nie znaleziono\n";
        }
    }
};
int main() {
    Grupa grupa;
    grupa.addStudent(1001, "Jan", "Kowalski");
    grupa.addStudent(1002, "Jan", "Niezbędny");
    grupa.addStudent(1003, "Anna", "Zaradna");
    grupa.addStudent(1101, "Magda", "Nowak");
    grupa.addStudent(1102, "Tadeusz", "Zielinski");
    grupa.addStudent(1010, "Wojciech", "Nowak");
    grupa.SzukajPoIndeksie(10099);
    grupa.SzukajPoNazwisku("Nowak");

}