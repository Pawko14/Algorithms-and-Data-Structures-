#include <iostream>

using namespace std;
 
struct Bag {
        double waga, zysk;
        double procent;
};

int main(){
        double L, N,w,v;
        int odp =0;

        cin >> L;
        cin >> N;
        Bag* bagaznik = new Bag[N];
        for (int i = 0; i < N; i++) {
                cin >> w >> v;
                bagaznik[i].waga = w;
                bagaznik[i].zysk = v;
                bagaznik[i].procent = v/w;
        }

        for (int i = 0; i < N;i++) {
                for (int j = 0; j < N; j++) {
                        if (bagaznik[i].procent > bagaznik[j].procent || (bagaznik[i].procent == bagaznik[j].procent && bagaznik[i].waga >= bagaznik[j].waga)) {
                                Bag pom = bagaznik[i];
                                bagaznik[i] = bagaznik[j];
                                bagaznik[j] = pom;
                        }
                        else if (bagaznik[i].procent == bagaznik[j].procent && bagaznik[i].waga == bagaznik[j].waga && bagaznik[i].zysk <= bagaznik[j].zysk) {
                                Bag pom = bagaznik[i];
                                bagaznik[i] = bagaznik[j];
                                bagaznik[j] = pom;
                        }
                }
        }

        int i = 0;
        int pom1 = 0;

        for (int i = 0; i < N; i++) {
                if (pom1 + bagaznik[i].waga <= L) {
                        pom1 += bagaznik[i].waga;
                        odp += bagaznik[i].zysk;
                }
        }
        cout << odp;
        delete[] bagaznik;
        return 0;
}