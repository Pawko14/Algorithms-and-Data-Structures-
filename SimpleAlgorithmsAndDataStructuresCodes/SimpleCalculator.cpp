#include<iostream>

using namespace std;

double kalk(double a, char znak, double b) {
        double pom;
        if (znak == '+') {
                pom = a + b;
                return pom;
        }
        else if (znak == '-') {
                pom = a - b;
                return pom;
        }
        else if (znak == '*') {
                pom = a * b;
                return pom;
        }
        else if (znak == '/') {
                pom = a / b;
                return pom;
        }
}

int main() {
        double a, b,pom1=0;
        int n,il;
        char znak;
        cout << "Podaj liczbe testow: ";
        cin >> n;
        for (int j = 0; j < n; j++) {
                cout << "Podaj liczbe liczb: ";
                cin >> il;
                cout << "Podaj 1 liczbe: ";
                cin >> a;
                cout << "Podaj znak: ";
                cin >> znak;
                cout << " Podaj " << 2 << " liczbe: ";
                cin >> b;
                pom1 = kalk(a, znak, b);
                for (int i = 0; i < il-2; i++) {
                                cout << "Podaj znak: ";
                                cin >> znak;
                                cout << "Podaj " << i+3 << " Liczbe: ";
                                cin >> b;
                                pom1 = kalk(pom1, znak, b);
                        }
                cout << pom1 << endl;
        }
        return 0;
}