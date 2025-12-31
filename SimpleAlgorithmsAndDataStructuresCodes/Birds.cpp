#include<iostream>

using namespace std;

int main() {
    int n, liczbap = 1, pomr = 0,poml=1;
    cin >> n;
    double m[100], suml = 0,sumr = 0;
    for (int i = 0; i < n;i++) {
        cin >> m[i];
    }

    suml = m[0];
    
    for (int i = 1; i < n; i++) {
        if (suml >= sumr) {
            sumr += m[n - 1 - pomr];
            pomr++;
        }
        else {
            suml += m[poml];
            poml++;
            liczbap++;
        }
    }
    if (n % 2 == 1 && suml == sumr) {
        cout << liczbap << " " << liczbap + 1;
    }
    else {
        cout << liczbap;
    }
    return 0;
}