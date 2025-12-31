#include<iostream>

using namespace std;

int* funkcja_c(int liczby[] , int n) {
        int w1, w2,licz=0;
        cin >> w1 >> w2;
        for (int i = 0; i < n; i++) {
                if (liczby[i] == w1) {
                        liczby[i] = w2;
                        licz++;
                }
        }
        cout << licz << endl;
        return liczby;
}
void funkcja_s(int liczby[], int n) {
        int k,suma=0;
        cin >> k;
        for (int i = 0; i < n/k+1; i++) {
                for (int j = 0; j < k; j++) {
                        if (k * i + j == n) {
                                break;
                        }
                        suma += liczby[(k*i) + j];
                }
                if (suma != 0) {
                        cout << suma << " ";
                }
                suma = 0;
        }
        cout << endl;
}
void funkcja_m(int liczby[], int n) {
        int p, k;
        int najm = 1000000;
        cin >> p >> k;
        if (p > n  || p > k || k<0) {
                cout << "#" << endl;

        }
        else {
                for (int i = p-1; i < k; i++) {
                        if (i < 0) {
                                i = 0;
                        }
                        if (i >= n) {
                                break;
                        }
                        if (najm > liczby[i]) {
                                najm = liczby[i];
                        }
                }
                cout << najm << endl;
        }
}

int main() {     
        int n,m;
        int liczby[1000] = { 0 };
        cin >> n;
        for (int i = 0; i < n; i++) {
                cin >> liczby[i];
        }
        cin >> m;
        for (int i = 0; i < m; i++) {
                char znak;
                cin >> znak;
                if (znak == 'c') {
                        funkcja_c(liczby , n);
                }
                else if (znak == 's') {
                        funkcja_s(liczby, n);
                }
                else if (znak == 'm') {
                        funkcja_m(liczby, n);
                }
        }
        return 0;
}