#include<iostream>
#include<string>

using namespace std;

struct Osoba {
        string Imie;
        int liczbaKluczy = 0;
};

struct Pokoj {
        int numerPokoju;
        Osoba* Klucznik;
};

void operacjaD(int indeks, string imie,Pokoj* pokoj) {
        Osoba* osoba = new Osoba;
        osoba->Imie = imie;
        osoba->liczbaKluczy += 1;
        //jesli klucznik istnieje
        if (pokoj[indeks].Klucznik != 0) {
                cout << pokoj[indeks].Klucznik->Imie << " " << pokoj[indeks].Klucznik->liczbaKluczy <<endl;
                pokoj[indeks].Klucznik->liczbaKluczy -= 1;
                if (pokoj[indeks].Klucznik->liczbaKluczy == 0) {
                        delete pokoj[indeks].Klucznik;
                }
        }
        else {
                cout << "#" <<endl;
        }
        pokoj[indeks].Klucznik = osoba;
}

void operacjaB(int indeks, int numerPokoju1, Pokoj* pokoj, int n) {
        int x = -1;
        for (int i = 0; i < n; i++) {
                if (pokoj[i].numerPokoju == numerPokoju1) {
                        x = i;
                        break;
                }
        }
        if (pokoj[indeks].Klucznik == 0) {
                cout << "#" <<endl;
        }
        else if(x == -1) {
                cout << "!" << endl;
        }
        else {
                pokoj[indeks].Klucznik->liczbaKluczy += 1;
                if (pokoj[x].Klucznik->liczbaKluczy > 0) {
                        pokoj[x].Klucznik->liczbaKluczy -= 1;
                }
                if (pokoj[x].Klucznik->liczbaKluczy == 0) {
                        delete pokoj[x].Klucznik;
                }
                pokoj[x].Klucznik = pokoj[indeks].Klucznik;
                cout << pokoj[indeks].Klucznik->Imie << " " << pokoj[indeks].Klucznik->liczbaKluczy;
        }
}

int main() {
        int n;
        cin >> n;
        Pokoj* pokoj = new Pokoj[n];
        for (int i = 0; i < n; i++) {
                cin >> pokoj[i].numerPokoju;
                pokoj[i].Klucznik = 0;
        }
        char operacja;
        cin >> operacja;
        while (operacja != 'Q') {
                if (operacja == 'D') {
                        int indeks;
                        string imie;
                        cin >> indeks >> imie;
                        operacjaD(indeks, imie,pokoj);
                }
                else if (operacja == 'B') {
                        int indeks;
                        int numerPokoju1;
                        cin >> indeks >> numerPokoju1;
                        operacjaB(indeks, numerPokoju1, pokoj,n);
                }
                cin >> operacja;
        }

        return 0;
}   