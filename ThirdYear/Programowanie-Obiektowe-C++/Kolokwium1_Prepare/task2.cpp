#include <algorithm>
#include <iostream>
#include <set>
#include <functional>
#include <vector>
#include <cmath>

using namespace std;

class FloatFunctor {
public: bool operator() (float a, float b) const{
        return round(a*10) < round(b*10);
    }
};

template <typename T, typename Compare = less<T>>
set<T, Compare> wspolne(vector<T> &a, vector<T> &b);

template <>
set<int> wspolne<int>(vector<int> &a, vector<int> &b) {
    set<int> s1(a.begin(), a.end());
    set<int> wynik;
    for (auto num: b) {
        if (s1.count(num)) {
            wynik.insert(num);
        }
    }
    return wynik;
}

template <>
set<float, FloatFunctor> wspolne<float, FloatFunctor>(vector<float> &a, vector<float> &b) {
    set<float, FloatFunctor> s1(a.begin(), a.end());
    set<float, FloatFunctor> wynik;
    for (auto num: b) {
        if (s1.count(num)) {
            wynik.insert(round(num*10)/10);
        }
    }
    return wynik;
}

int main() {
    vector<int> ia = {1,2,3,4,-5};
    vector<int> ib = {4,-5,6,7,8};

    set<int> iwynik = wspolne<int>(ia, ib);
    for_each(iwynik.begin(), iwynik.end(), [](int num){cout << num << " ";});
    cout << endl;

    vector<float> fa = {1.55, 4.54, 1.3, 34, -0.5};
    vector<float> fb = {-0.5, 4.54, 45.7, 98.3, -89};

    set<float, FloatFunctor> fwynik = wspolne<float, FloatFunctor>(fa, fb);
    for (float num: fwynik) {
        cout << num << " ";
    }
    cout << endl;


}