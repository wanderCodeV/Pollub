#include <bits/stdc++.h>

using namespace std;

class InvalidType {
    public:
    string what() {
        return "4. Niewlasciwy typ danych";
    }
};
int main() {
    int sum, card, att;
    sum = card = att = 0;
    while(true) {
        try{
            att++;
            cout << "Wylosuj liczbe: ";
            if (!(cin >> card)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidType();
            }

            if (card <= 0 || card > 10) {
                throw out_of_range("3. Podaj liczbe z zakresu [1,10]");
            }

            if (sum + card > 21) {
                throw -1;
            }

            sum += card;
            if (sum == 21) {
                throw "2. Osiagnales oczko po " + to_string(att) +  " probach";
            }

            cout << "Aktualna suma " << sum << endl;
        }
        catch (string msg) {
            cout << msg << endl;
            break;
        }
        catch (int ex) {
            cout <<"1. Suma zostala przekroczona";
        }
        catch (out_of_range& oor) {
            cout << oor.what() << endl;
        }
        catch (InvalidType& ia) {
            cout << ia.what() << endl;
        }
    }
}