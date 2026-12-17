# Zadania z kolokwium (C++)

## Zadanie 1: Klasy abstrakcyjne i polimorfizm
* Zbuduj klasę **czysto wirtualną** o nazwie `Figura`, która posiada pole `float wymiar` i odpowiadający mu konstruktor typu `protected`.
* Utwórz klasę dziedziczącą po klasie `Figura` o nazwie `Kwadrat`, która posiada konstruktor korzystający z konstruktora nadklasy.
* W klasie `Kwadrat` utwórz funkcję wirtualną `obliczPole()` obliczającą pole kwadratu o boku `wymiar`.
* Utwórz klasę dziedziczącą po klasie `Figura` o nazwie `Kolo`, która posiada konstruktor korzystający z konstruktora nadklasy.
* W klasie `Kolo` utwórz funkcję wirtualną `obliczPole()` obliczającą pole koła o promieniu `wymiar`.
* Konstruktory klas powinny przyjmować argument `wymiar`, a w przypadku niepodania go przyjmować wartość domniemaną równą `1.0`.
* W funkcji `main()` przetestuj działanie metod `obliczPole()` dla kwadratu o boku równym `2.0` i koła o wartości domniemanej promienia.

---

## Zadanie 2: Szablony funkcji i specjalizacja (STL)
* Utwórz funkcję szablonową `wspolne()`, która jako parametr przyjmie dwa kontenery typu `vector` przechowujące dane tego samego typu określonego poprzez szablon.
* Funkcja powinna wyznaczyć część wspólną zbiorów i zapisać ją w nowym kontenerze typu `set` zwracanym jako wynik działania funkcji.
* Za pomocą pełnej specjalizacji należy zdefiniować funkcję tak, aby możliwe było jej uruchomienie dla danych typu `int` oraz `float`.
* W przypadku typu `float` wynikowy kontener typu `set` powinien zostać zbudowany tak, aby porównywał i zapisywał elementy z dokładnością do 1. miejsca po przecinku.
* Zbuduj program testujący działanie funkcji `wspolne()` dla zbiorów typu `int` oraz `float`.

---

## Zadanie 3: Kontener `map` i klasa `Grupa`
* Utwórz kontener typu `map` o nazwie `Studenci`, który przechowuje unikatowy klucz reprezentujący `NumerIndeksu` (liczba typu `int`) oraz parę wartości `student` typu `pair`, odpowiadającą dwóm łańcuchom znaków reprezentującym Imię i Nazwisko studenta.
* Zbuduj klasę `Grupa` zawierającą pole typu mapa przechowujące listę studentów i 2 metody:
  * `SzukajPoIndeksie()` – wyszukującą studenta po podanym w argumencie numerze indeksu i drukującą informację w formacie „NumerIndeksu: Imię, Nazwisko”,
  * `SzukajPoNazwisku()` – wyszukującą studenta po podanym w argumencie nazwisku i drukującą informacje o wszystkich studentach o podanych nazwiskach.
* W przypadku niepowodzenia, każda z funkcji powinna wyświetlić informację „Nie znaleziono”.
* Przetestuj program dla następujących danych:
  * `1001 Jan Kowalski`
  * `1002 Jan Niezbędny`
  * `1003 Anna Zaradna`
  * `1101 Magda Nowak`
  * `1102 Tadeusz Zielinski`
  * `1010 Wojciech Nowak`