#include <iostream>
#include<string>

using namespace std;

int main()
{
        int n;
        cin >> n;
        int* tab = new int[n];
        string* Imiona = new string[n];

        for (int i = 0; i < n;i++) {
                tab[i] = 0;
                Imiona[i] = "";
        }

        int liczbaMiejsc,pom,pom1;
        liczbaMiejsc = n;
        pom = 0;
        int q = 0;

        string Operacja,Imie;
        cin >> Operacja;
        while(Operacja != "koniec") {
                if (Operacja == "przychodzi") {
                        if (liczbaMiejsc != 0) {
                                cin >> Imie;
                                liczbaMiejsc--;
                                Imiona[pom] = Imie;
                                pom++;
                                if (pom == n) {
                                        pom = 0;
                                }
                        }
                        else {
                                cout << "Wszystkie miejsca zajete";
                        }

                }
                if (Operacja == "wypisz") {
                        for (int i = 0; i < n; i++) {
                                cout << Imiona[i] << endl;
                        }
                }
                if (Operacja == "wolne") {
                        cin >> pom1;
                        for (int i = 0; i < pom1;i++) {
                                if (Imiona[q] != "") {
                                        cout << Imiona[q] << endl;
                                        Imiona[q] = "";
                                        q++;
                                }
                                else {
                                        while (Imiona[q] == "" && liczbaMiejsc < n) {
                                                q++;
                                                if (q == n) {
                                                        q = 0;
                                                }
                                        }
                                }
                                liczbaMiejsc++;
                        }
                }
                cin >> Operacja;
        }

        delete[] tab;
        return 0;
}