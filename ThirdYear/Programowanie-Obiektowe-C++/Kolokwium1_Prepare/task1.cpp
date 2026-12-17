#include <iostream>
#include <math.h>

using namespace std;

class Figura {
protected:
    float wymiar;
    Figura(float rozmiar = 1.0) : wymiar(rozmiar) {};
public:
    virtual ~Figura() {};
    virtual float obliczPole() = 0;
};

class Kwadrat: public Figura {
public:
    Kwadrat(float wymiar = 1.0) : Figura(wymiar) {};
    float obliczPole() override;
};

float Kwadrat::obliczPole() {
    return this->wymiar*this->wymiar;
}

class Kolo : public Figura {
public:
    Kolo(float wymiar = 1.0) : Figura(wymiar) {};
    float obliczPole() override;
};

float Kolo::obliczPole() {
    return M_PI*wymiar*wymiar;
}

int main() {

    Kwadrat kw(2.0);
    Kolo ko;

    cout << "Pole kola = " << ko.obliczPole() << endl;
    cout << "Pole kwadratu = " << kw.obliczPole() << endl;

    return 0;
}