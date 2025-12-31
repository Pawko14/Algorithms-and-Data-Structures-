//Basic jest struktura podstawowa, ale Root nazywa sie u mnie zwykle header. Jeszcze zamiast nazywac node'y rodzicem i dzieckiem preferuje rodzic i lisc 

#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstdio>

using namespace std;

struct Basic {
    int Liczba;
    Basic** basic;

    explicit Basic(int liczba) {
        this->Liczba = liczba;
        this->basic = nullptr;
    }

    void DodanieDzieci(int k) {
        basic = new Basic * [k];
        for (int i = 0; i < k; i++) {
            basic[i] = nullptr;
        }
    }
};

//Sprawdzam czy basic jest rootem/headerem 

int CzyRoot(int n1, int k, Basic* basic, Basic* header) {
    if (basic == header) {
        return n1;
    }
    else {
        return k;
    }
}

void I(int x, int x1, Basic* basic, int n1, int k,Basic* header) {
    if (basic->Liczba == x) {
        printf("%d exist\n", x);
        return;
    }

    if (basic->Liczba == -1) {
        basic->Liczba = x;
    }
    else {
        int Wielkosc;
        Wielkosc = CzyRoot(n1, k, basic, header);

        int pom = x1 % Wielkosc;
        if (basic->basic == nullptr) {
            basic->DodanieDzieci(Wielkosc);
        }
        if (basic->basic[pom] == nullptr) {
            basic->basic[pom] = new Basic(- 1);
        }
        I(x, x1 / Wielkosc, basic->basic[pom], n1,  k, header);
    }
}


bool L(int x, int x1, Basic* basic,Basic* header,int n1,int k) {
    Basic* X = basic;
    int Liczba = x1;

    while (X != nullptr) {
        if (X->Liczba == x) {
            return 1;
        }
        if (X->basic == nullptr) {
            return 0;
        }
        int Wielkosc;
        Wielkosc = CzyRoot(n1, k, X, header);
        if (X->basic[Liczba % Wielkosc] == nullptr) {
            return 0;
        }
        else {
            int a = Liczba / Wielkosc;
            X = X->basic[Liczba % Wielkosc];
            Liczba = a;
        }
    }
    return 0;
}

//Sprawdzanie czy rodzic nie stal sie lisciem

void CzyPusty(Basic* basic,Basic* header,int n1,int k) {
    bool Pusta = true;
    int Wielkosc;
    Wielkosc = CzyRoot(n1, k, basic, header);
    for (int i = 0; i < Wielkosc; i++) {
        if (basic->basic[i] != nullptr) {
            Pusta = false;
            break;
        }
    }
    if (Pusta) {
        delete[] basic->basic;
        basic->basic = nullptr;
    }
}

//Funkcja do szukania liscia i jego rodzica. Zwracam rodzica zeby pozniej latwo usunac liscia

Basic* Dpom(Basic* basic,Basic* header,int n1,int k) {
    int Wielkosc;
    Wielkosc = CzyRoot(n1, k, basic, header);
    for (int i = 0; i < Wielkosc; i++) {
        if (basic->basic[i] != nullptr) {
            if (basic->basic[i]->Liczba != -1) {
                if (basic->basic[i]->basic == nullptr) {
                    return basic;
                }
                else {
                    return Dpom(basic->basic[i],header,n1,k);
                }
            }
        }

    }
    return nullptr;
}

void D(int x, int x1, Basic* basic,Basic* header, Basic* higher,int n1,int k) {

    if (basic == nullptr) {
        printf("%d not exist\n", x);
        return;
    }

    //Szukamy liczby w drzewie

    if (basic->Liczba != x) {
        if (basic->basic != nullptr) {
            if (basic == higher) {
                D(x, x1 / n1, basic->basic[x1 % n1],header, higher,n1,k);
            }
            else {
                D(x, x1 / k, basic->basic[x1 % k],header, basic,n1,k);
            }
        }
        else {
            printf("%d not exist\n", x);
        }
    }

    //Liczba Znaleziona Ale basic jest rodzicem

    if (basic->Liczba == x && basic->basic != nullptr) {
        Basic* PrzedOstatni = Dpom(basic,header,n1,k);
        if (PrzedOstatni != nullptr) {
            int Wielkosc;
            Wielkosc = CzyRoot(n1, k, PrzedOstatni, header);
            for (int i = 0; i < Wielkosc; i++) {
                if (PrzedOstatni->basic[i] != nullptr && PrzedOstatni->basic[i]->Liczba != -1) {
                    Basic* Temp = PrzedOstatni->basic[i];
                    basic->Liczba = Temp->Liczba;
                    delete[] Temp->basic;
                    delete Temp;
                    PrzedOstatni->basic[i] = nullptr;
                    // Sprawdzam czy przedostatni node nie ma samych nullptr w basic[]. Jak ma to po prostu ustawiam mu basic = nullptr
                    CzyPusty(PrzedOstatni,header,n1,k);
                    break;
                }
            }
        }
    }

    //Liczba znaleziona i liczba jest lisciem

    if (basic->Liczba == x && basic->basic == nullptr) {
        int Wielkosc;
        Wielkosc = CzyRoot(n1, k, basic, header);
        for (int i = 0; i < Wielkosc; i++) {
            if (higher->basic[i] == basic) {
                delete higher->basic[i];
                higher->basic[i] = nullptr;
                break;
            }
        }
        // tu sprawdzam czy rodzic nie stal sie lisciem
        CzyPusty(higher,header,n1,k);
    }
}

void P(Basic* basic,Basic* header,int n1,int k) {
    printf("%d ", basic->Liczba);
    if (basic->basic != nullptr) {
        int Wielkosc = CzyRoot(n1, k, basic, header);
        for (int i = 0; i < Wielkosc; i++) {
            if (basic->basic[i] != nullptr) {
                if (basic->basic[i]->Liczba != -1) {
                    P(basic->basic[i],header,n1,k);
                }
            }
        }
    }
    return;

}

int main() {

    int n, x=0, najm, najw, n1, k;
    char Znak;
    bool czyIstnieje;
    scanf("%d", &n);
    scanf("%d %d", &najm, &najw);
    scanf("%d %d", &n1, &k);
    Basic header = Basic(- 1);

    for (int i = 0; i < n; i++) {
        scanf(" %c", &Znak);
        if (Znak != 'P') {
            scanf("%d", &x);
        }
        if (Znak == 'I') {
            I(x, x, &header, n1,k,&header);
        }
        else if (Znak == 'L') {
            czyIstnieje = L(x, x, &header,&header,n1,k);
            if (czyIstnieje) {
                printf("%d exist\n", x);
            }
            else {
                printf("%d not exist\n", x);
            }
        }
        else if (Znak == 'D') {
            D(x, x, &header, &header,&header,n1,k);
        }
        else if (Znak == 'P') {
            P(&header,&header,n1,k);
            printf("\n");
        }
        else {
            break;
        }
    }
    return 0;
}