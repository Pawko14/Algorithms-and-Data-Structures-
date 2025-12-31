#include <iostream>

using namespace std;

void Sort(int* tab, int poczatek, int koniec) {
        int k = 1;
        int pom = 0;
        int pom1 = 0;
        int temp;
        while (k <= koniec+1) {
                k *= 2;
                pom++;
        }
        k /= 2;
        k--;
        while (k != 1) {
                for (int i = 0; i +k < koniec;i += k){
                        cout <<"x: "<<pom << " " << i * k << " " << (i + 1) * k << endl;
                        if (tab[i*k] > tab[(i+1)*k]) {
                                temp = tab[i*k];
                                tab[i*k] = tab[(i+1)*k];
                                tab[(i+1)*k] = temp;
                                cout << tab[i*k] << " " << tab[(i+1)*k] << endl;
                        }

                }
                k++;
                k /= 2;
                k--;

        }
}


void InSort(int* tab, int n) {

        int k = 1;
        int temp;
        while (k <= n) {
                k *= 2;
        }
        k /= 2;
        k--;
        while (k != 0) {
                for (int i = 0; i < n; i++) {
                        int x = tab[i];
                        int j = i;
                        while (j > 0 && x < tab[j - k] && j - k >= 0) {
                                tab[j] = tab[j - k];
                                j = j - k;
                        }
                        tab[j] = x;
                }
                if (k == 1) {
                        k = 0;
                }
                else {
                        k++;
                        k /= 2;
                        k--;
                }
        }
        
}
int main()
{
        int n;
        cin >> n;
        int* tab = new int[n];

        for (int i = 0; i < n;i++) {
                cin >> tab[i];
        }

        InSort(tab, n);

        for (int i = 0; i < n; i++) {
                cout << tab[i] << " ";
        }

        return 0;
}