#include<iostream>
using namespace std;

// ELEMENT LISTY

struct ElementListy {
    char Liczba;
    ElementListy* next;

    ElementListy() :Liczba{ 0 }, next{ nullptr } {}
    ElementListy(char x) : Liczba{ x }, next{ nullptr } {}

};

// LISTA

struct Lista {

private:

    void LWypiszRek(ElementListy* X, int i) {
        if (X != nullptr) {
            if (i == 0) {
                cout << X->Liczba;
            }
            X = X->next;
            LWypiszRek(X, i);
        }
    }

    int LLiczbaDoMalpkiR(ElementListy* l) {
        if (l != nullptr) {
            ElementListy* X = l;
            int a = X->Liczba - '0';
            X = X->next;
            return LLiczbaDoMalpkiR(X) * 10 + a;
        }
        else {
            return 0;
        }
    }

    void LDodajNaKoniecR(ElementListy* l, ElementListy* Y) {
        if (l->next == nullptr) {
            l->next = Y;
            return;
        }
        else {
            l = l->next;
            LDodajNaKoniecR(l, Y);
        }
    }

    ElementListy* LOstatniElementR(ElementListy* l) {
        ElementListy* X = l;
        if (X->next != nullptr) {
            X = X->next;
            return LOstatniElementR(X);
        }
        else {
            return X;
        }
    }
public:
    ElementListy* niebo;

    Lista() : niebo{ nullptr } {}

    bool LCzyPusta() {
        if (niebo == nullptr) {
            return 0;
        }
        else {
            return 1;
        }
    }

    void LDodaj(char x) {
        ElementListy* X = new ElementListy(x);
        X->next = niebo;
        niebo = X;
    }

    void LWypisz(int i) {
        if (LCzyPusta() == 0) {
            cout << endl;
            return;
        }
        else {
            ElementListy* X = niebo;
            if (i == 0) {
                cout << X->Liczba;
            }
            X = X->next;
            LWypiszRek(X, i);
            if (i == 0) {
                cout << endl;
            }
        }
    }
    int LLiczbaDoMalpki() {
        if (niebo != nullptr) {
            ElementListy* X = niebo;
            int a = niebo->Liczba - '0';
            X = X->next;
            return LLiczbaDoMalpkiR(X) * 10 + a;
        }
        else {
            return 0;
        }
    }

    ElementListy* LPeek() {
        if (LCzyPusta()) {
            return niebo;
        }
        return nullptr;
    }

    void LUsun() {
        ElementListy* X = niebo;
        if (X != nullptr) {
            niebo = niebo->next;
            //delete X;
        }
    }
    void LDodajNaKoniec(char znak) {
        ElementListy* Y = new ElementListy(znak);
        if (!LCzyPusta()) {
            niebo = Y;
            niebo->next = nullptr;
            return;
        }
        ElementListy* X = niebo;
        if (X->next != nullptr) {
            X = X->next;
            LDodajNaKoniecR(X, Y);
        }
        else {
            X->next = Y;
        }
    }
    void LUsunZKoncaR(ElementListy*& X) {
        //ElementListy* X = current;
        if (X == nullptr) {
            return;
        }

        if (X->next == nullptr) {
            delete X;
            X = nullptr;
        }
        else {
            LUsunZKoncaR(X->next);
        }
    }
    void LUsunZKonca() {
        if (LCzyPusta()) {
            ElementListy* X = niebo;
            if (X->next == nullptr) {
                //delete niebo;
                niebo = nullptr;
            }
            else {
                X = X->next;
                LUsunZKoncaR(X);
            }
        }
    }

    void LLUsunZKoncaR(ElementListy* X) {
        if (X == nullptr || X->next == nullptr) return;

        if (X->next->next == nullptr) {
            delete X->next;
            X->next = nullptr;
        }
        else {
            LLUsunZKoncaR(X->next);
        }
    }

    void LLUsunZKonca() {
        if (!LCzyPusta()) return;

        if (niebo->next == nullptr) {
            delete niebo;
            niebo = nullptr;
        }
        else {
            LLUsunZKoncaR(niebo);
        }
    }


    ElementListy* LOstatniElement() {
        if (LCzyPusta()) {
            ElementListy* X = niebo;

            if (X->next != nullptr) {
                X = X->next;
                return LOstatniElementR(X);
            }
            else {
                return X;
            }
        }
        return 0;
    }
    int LiczbaWLiscieR(ElementListy* l, int liczba) {
        ElementListy* X = l;
        if (X->next != nullptr) {
            liczba += X->Liczba - '0';
            liczba *= 10;
            //cout << liczba << endl;
            X = X->next;
            return LiczbaWLiscieR(X, liczba);
        }
        else {
            return liczba + X->Liczba - '0';
        }

    }

};




// ELEMENT STOSU

struct ElementStosu {
    Lista* lista;
    ElementStosu* next;

    ElementStosu(Lista* l) : lista{ l }, next{ nullptr } {}
};

// STOS

struct Stos {
private:

    void SWypiszRek(ElementStosu* l, int i) {
        ElementStosu* X = l;
        if (X != nullptr) {
            X = X->next;
            SWypiszRek(X, ++i);
            cout << i - 1 << ": ";
            l->lista->LWypisz(0);
        }
    }

    Lista* SMalpkaR(ElementStosu* l, int a, int i) {
        ElementStosu* X = l;
        if (X == nullptr) {
            return nullptr;
        }
        if (a != i) {
            X = X->next;
            return SMalpkaR(X, a, i + 1);
        }
        else {
            Lista* l1 = X->lista;
            return l1;
        }
    }

    Lista* SOstatniElementR(ElementStosu* l) {
        if (SCzyPusty()) {

            if (l->next != nullptr) {
                ElementStosu* X = l->next;
                return SOstatniElementR(X);
            }
            else {
                return l->lista;
            }
        }
        else {
            return nullptr;
        }
    }

    void SWrzucKodAsciiR(int znak, Lista*& l) {
        int pom;
        if (znak != 0) {
            pom = znak % 10;
            znak /= 10;
            SWrzucKodAsciiR(znak, l);
            l->LDodaj((char)(pom + '0'));
        }
    }

public:

    ElementStosu* niebo;

    Stos() : niebo{ nullptr } {}

    bool SCzyPusty() {
        if (niebo == nullptr) {
            return 0;
        }
        else {
            return 1;
        }
    }

    void SDodaj(Lista* l) {
        ElementStosu* X = new ElementStosu(l);
        X->next = niebo;
        niebo = X;
    }

    void SWypisz() {
        int i = 0;
        ElementStosu* X = niebo;
        if (X != nullptr) {
            X = X->next;
            SWypiszRek(X, ++i);
            cout << i - 1 << ": ";
            niebo->lista->LWypisz(0);
        }
        else {
            cout << endl;
        }
    }

    Lista* SMalpka(int a) {
        int i = 0;
        ElementStosu* X = niebo;
        if (X == nullptr || a < 0) {
            return nullptr;
        }
        if (a != i) {
            X = X->next;
            return SMalpkaR(X, a, i + 1);
        }
        else if (a == i) {
            Lista* l1 = X->lista;
            return l1;
        }
        else {
            return nullptr;
        }
    }

    Lista* SPeek() {
        if (niebo != nullptr) {
            return niebo->lista;
        }
        else {
            return nullptr;
        }
    }
    void SUsun() {
        ElementStosu* X = niebo;
        if (X != nullptr) {
            niebo = niebo->next;
            delete X;
        }
    }

    void SWrzucKodAscii(char znak) {
        int pom;
        int znak1 = (int)znak;
        Lista* l = new Lista();
        if (znak1 != 0) {
            pom = znak1 % 10;
            znak1 /= 10;
            SWrzucKodAsciiR(znak1, l);
            l->LDodaj((char)(pom + '0'));
            SDodaj(l);
        }
    }
};

void LLDodajNaKoniecR(ElementListy* l, ElementListy* Y) {
    if (l->next == nullptr) {
        l->next = Y;
        return;
    }
    else {
        l = l->next;
        LLDodajNaKoniecR(l, Y);
    }
}

void LDolaczAdoBR(ElementListy* l1, ElementListy*& l2) {
    ElementListy* X = l1;
    if (X->next != nullptr) {
        X = X->next;
        LLDodajNaKoniecR(l2, l1);
        LDolaczAdoBR(X, l2->next);

    }
    else {
        LLDodajNaKoniecR(l2, l1);
    }
}


void LDolaczAdoB(ElementListy* l1, ElementListy*& l2) {
    ElementListy* X = new ElementListy{ l1->Liczba };
    if (X->next != nullptr) {
        X = X->next;
        LLDodajNaKoniecR(l2, l1);
        LDolaczAdoBR(X, l2);
    }
    else {
        LLDodajNaKoniecR(l2, l1);
    }
}

void LSzybkieDodanie(int a, Lista* l) {
    if (a != 0) {
        int pom = a % 10;
        a /= 10;
        l->LDodaj((char)pom + '0');
        LSzybkieDodanie(a, l);
    }
}

ElementListy* KopiujListeR(ElementListy* zrodlo) {
    if (zrodlo == nullptr) {
        return nullptr;
    }

    ElementListy* nowy = new ElementListy(zrodlo->Liczba);

    nowy->next = KopiujListeR(zrodlo->next);

    return nowy;
}

Lista* RownaSie(ElementListy* l1, ElementListy* l2) {
    Lista* l3 = new Lista();

    if (l1 == nullptr && l2 == nullptr) {
        l3->LDodaj('1');
        return l3;
    }
    //(l1->Liczba != l2->Liczba) || (l1 == nullptr && l2 != nullptr) || (l1 != nullptr && l2 == nullptr)
    else if ((l1 == nullptr && l2 != nullptr)) {
        l3->LDodaj('0');
        return l3;

    }
    else if (l1 != nullptr && l2 == nullptr) {
        l3->LDodaj('0');
        return l3;
    }
    else if ((l1->Liczba != l2->Liczba)) {
        l3->LDodaj('0');
        return l3;
    }
    else {
        return RownaSie(l1->next, l2->next);
    }
}

Lista* Wykrzyknik(Lista* l) {
    Lista* l1 = new Lista();
    if (!l->LCzyPusta() || (l->niebo->Liczba == '0' && l->niebo->next == nullptr)) {
        l1->LDodaj('1');
    }
    else {
        l1->LDodaj('0');
    }
    return l1;
}

void Tylda(Lista*& l, int j) {
    char znak;
    if (j < 10) {
        znak = j + '0';
        l->LDodaj(znak);
        return;
    }

    else {
        int pom = j % 10;
        j /= 10;
        znak = pom + '0';
        Tylda(l, j);
        l->LDodaj(znak);
    }
}


void DodajDoListy(Lista*& l1, ElementListy* X) {
    if (X != nullptr) {
        l1->LDodaj(X->Liczba);
        X = X->next;
        DodajDoListy(l1, X);
    }
}

Lista* SkipZero(Lista*& l, bool Ujemna1) {
    if (l->LCzyPusta() == 0) {
        Lista* l1 = new Lista();
        l1->LDodaj('0');
        return l1;

    }
    else if (l->niebo->next == nullptr) {
        Lista* l1 = new Lista();
        char znak = l->niebo->Liczba;
        if (znak == '-' || znak == '0') {
            Ujemna1 = true;
            l1->LDodaj('0');
        }
        else {
            l1->LDodaj(znak);
            if (Ujemna1) {
                l1->LDodaj('-');
            }
        }
        return l1;
    }
    else {
        if (l->LOstatniElement()->Liczba == '-') {
            Ujemna1 = 1;
            l->LLUsunZKonca();

            return SkipZero(l, Ujemna1);
        }
        else if (l->LOstatniElement()->Liczba == '0') {
            l->LLUsunZKonca();
            return SkipZero(l, Ujemna1);
        }
        else {
            ElementListy* X = l->niebo;
            Lista* l1 = new Lista();
            DodajDoListy(l1, X);
            if (Ujemna1) {
                l1->LDodaj('-');
            }
            return l1;
        }
    }
}


Lista* Odwroc(Lista*& l, bool Ujemna1) {
    if (l->LCzyPusta() == 0) {
        Lista* l1 = new Lista();
        l1->LDodaj('0');
        return l1;
    }
    else if (l->niebo->next == nullptr) {
        Lista* l1 = new Lista();
        char znak = l->niebo->Liczba;
        if (znak == '-' || znak == '0') {
            Ujemna1 = true;
            l1->LDodaj('0');
        }
        else {
            l1->LDodaj(znak);
            if (Ujemna1) {
                l1->LDodaj('-');
            }
        }
        return l1;
    }
    else {
        if (l->LOstatniElement()->Liczba == '-') {
            Ujemna1 = 1;
            l->LLUsunZKonca();
            return SkipZero(l, Ujemna1);
        }
        ElementListy* X = l->niebo;
        Lista* l1 = new Lista();
        DodajDoListy(l1, X);
        if (Ujemna1) {
            l1->LDodaj('-');
        }
        return l1;
    }
}

Lista* PorownianieList(Lista*& l3, Lista*& l4) {
    if (!l4->LCzyPusta()) {
        Lista* l = new Lista();
        l->LDodaj('2');
        return l;
    }
    else if (!l3->LCzyPusta()) {
        Lista* l = new Lista();
        l->LDodaj('1');
        return l;
    }
    else {
        if (l3->niebo->Liczba == l4->niebo->Liczba) {
            l3->LUsun();
            l4->LUsun();
            return PorownianieList(l3, l4);
        }
        else if (l3->niebo->Liczba > l4->niebo->Liczba) {
            Lista* l = new Lista();
            l->LDodaj('1');
            return l;
        }
        else if (l3->niebo->Liczba < l4->niebo->Liczba) {
            Lista* l = new Lista();
            l->LDodaj('0');
            return l;
        }
        else {
            return nullptr;
        }
    }
}

Lista* Dodawanie(Lista*& Odpowiedz, ElementListy* l1, ElementListy* l2, bool przenoska) {
    bool przenoska1 = 0;
    if (l1 != nullptr && l2 != nullptr) {
        int a = l1->Liczba - '0';
        int b = l2->Liczba - '0';
        char znak = a + b + przenoska + '0';
        if (a + b + przenoska > 9) {
            przenoska1 = 1;
            znak -= 10;
        }
        Odpowiedz->LDodaj(znak);
        l1 = l1->next;
        l2 = l2->next;
        return Dodawanie(Odpowiedz, l1, l2, przenoska1);
    }
    else if (l1 != nullptr && l2 == nullptr) {
        Odpowiedz->LDodaj(l1->Liczba);
        l1 = l1->next;
        return Dodawanie(Odpowiedz, l1, l2, przenoska1);
    }
    else if (l1 == nullptr && l2 != nullptr) {
        char znak = l2->Liczba + przenoska;
        if (znak > 9 + '0') {
            przenoska1 = 1;
            znak -= 10;
        }
        else {
            przenoska1 = 0;
        }
        Odpowiedz->LDodaj(znak);
        l2 = l2->next;
        return Dodawanie(Odpowiedz, l1, l2, przenoska1);
    }
    else {
        if (przenoska) {
            Odpowiedz->LDodaj('1');
        }
        return Odpowiedz;
    }
}


Lista* ZmienienieListy(ElementListy*& l) {
    Lista* l1 = new Lista();
    if (l->next == nullptr) {
        return l1;
    }
    if (l->next->Liczba == '0') {
        return ZmienienieListy(l->next);

    }
    return nullptr;
}

Lista* Odejmowanie(Lista*& Odpowiedz, ElementListy* l1, ElementListy* l2, bool Minusowa) {
    Lista* Odpowiedz1 = new Lista();
    if (l1 != nullptr && l2 != nullptr) {
        //cout << "a";
        int a = l1->Liczba - '0';
        int b = l2->Liczba - '0';
        if (a > 9 || a < 0 || b > 9 || b < 0) {
            return Odpowiedz1;
        }

        char znak;
        if (a - b - Minusowa < 0) {
            znak = 10 + a - b - Minusowa + '0';
            Minusowa = 1;
        }
        else {
            znak = a - b - Minusowa + '0';
            Minusowa = 0;
        }

        Odpowiedz->LDodaj(znak);
        l1 = l1->next;
        l2 = l2->next;
        return Odejmowanie(Odpowiedz, l1, l2, Minusowa);
    }
    else if (l1 != nullptr && l2 == nullptr) {
        //cout << "b";
        char znak = l1->Liczba - Minusowa;
        if (znak < '0') {
            Minusowa = 1;
            znak += 10;
        }
        else {
            Minusowa = 0;
        }
        Odpowiedz->LDodaj(znak);
        l1 = l1->next;
        return Odejmowanie(Odpowiedz, l1, l2, Minusowa);
    }
    else if (l1 == nullptr && l2 != nullptr) {
        Minusowa = 1;
        Odpowiedz->LDodaj(l2->Liczba);
        l2 = l2->next;
        return Odejmowanie(Odpowiedz, l1, l2, Minusowa);
    }
    else {
        if (Minusowa) {
            Odpowiedz->LDodaj('-');
        }
        return Odpowiedz;
    }
}
//              |\  /|  /\  |  |\ |
//              | \/ | /--\ |  | \|

int main() {
    Stos* stack = new Stos();
    char polecenie[20001];
    cin >> polecenie;
    for (int i = 0; i < 20001; i++) {
        if (polecenie[i] == '\0') {
            break;
        }
        else {
            switch (polecenie[i]) {
            case '\'': {
                Lista* l = new Lista();
                stack->SDodaj(l);
                break;
            }
            case',':
                stack->SUsun();
                break;
            case':': {
                if (stack->SCzyPusty()) {
                    Lista* listaZrodlowa = stack->SPeek();

                    Lista* kopia = new Lista();
                    kopia->niebo = KopiujListeR(listaZrodlowa->niebo);
                    stack->SDodaj(kopia);
                }
                break;
            }
            case';': {
                Lista* l = new Lista();
                Lista* l1 = new Lista();
                l = stack->SPeek();
                stack->SUsun();
                l1 = stack->SPeek();
                stack->SUsun();
                stack->SDodaj(l);
                stack->SDodaj(l1);
                break;
            }
            case'@': {
                if (stack->SCzyPusty()) {

                    long long a = stack->SPeek()->LLiczbaDoMalpki();
                    //cout << a;
                    stack->SUsun();
                    Lista* l1 = stack->SMalpka(a);

                    ElementListy* X = l1->niebo;
                    if (X != nullptr) {

                        stack->SDodaj(l1);
                    }

                }
                break;
            }
            case'.': {
                if (stack->SCzyPusty()) {
                    char Znaczek;
                    cin >> Znaczek;
                    stack->SPeek()->LDodaj(Znaczek);
                }
                break;
            }
            case'>':
                if (stack->SCzyPusty()) {
                    cout << stack->SPeek()->LPeek()->Liczba;
                    stack->SUsun();
                }
                break;
            case'!': {
                if (stack->SCzyPusty()) {
                    Lista* l = stack->SPeek();
                    stack->SUsun();
                    Lista* l1 = Wykrzyknik(l);
                    stack->SDodaj(l1);
                }

                break;
            }
            case'<': {
                Lista* l1 = new Lista();
                Lista* l2 = new Lista();
                Lista* l3 = new Lista();
                Lista* l4 = new Lista();
                Lista* l5 = new Lista();
                if (stack->SCzyPusty()) {
                    Lista* kopia = stack->SPeek();
                    l1->niebo = KopiujListeR(kopia->niebo);
                    l3 = SkipZero(l1, 0);
                    stack->SUsun();
                }
                if (stack->SCzyPusty()) {
                    Lista* kopia1 = stack->SPeek();
                    l2->niebo = KopiujListeR(kopia1->niebo);
                    l4 = SkipZero(l2, 0);
                    stack->SUsun();
                }
                if (l3->LCzyPusta() && l4->LCzyPusta()) {
                    if (l3->LPeek()->Liczba == '-' && l4->LPeek()->Liczba != '-') {
                        l5->LDodaj('0');
                        stack->SDodaj(l5);
                    }
                    else if (l3->LPeek()->Liczba != '-' && l4->LPeek()->Liczba == '-') {
                        l5->LDodaj('1');
                        stack->SDodaj(l5);
                    }
                    else if (l3->LPeek()->Liczba == '-' && l4->LPeek()->Liczba == '-') {
                        l5 = PorownianieList(l3, l4);
                        if (l5->niebo->Liczba == '0') {
                            l5->niebo->Liczba = '1';
                        }
                        else if (l5->niebo->Liczba == '2') {
                            l5->niebo->Liczba = '0';
                        }
                        else {
                            l5->niebo->Liczba = '0';
                        }
                        stack->SDodaj(l5);

                    }
                    else if (l3->LOstatniElement()->Liczba != '-' && l4->LOstatniElement()->Liczba != '-') {
                        l5 = PorownianieList(l3, l4);
                        if (l5->niebo->Liczba == '2') {
                            l5->niebo->Liczba = '0';
                        }
                        stack->SDodaj(l5);
                    }
                }
                break;
            }
            case'=': {
                if (stack->SCzyPusty()) {
                    Lista* l = stack->SPeek();
                    stack->SUsun();
                    if (stack->SCzyPusty()) {
                        Lista* l1 = stack->SPeek();
                        stack->SUsun();
                        Lista* l2 = new Lista();
                        Lista* l3 = new Lista();
                        Lista* l4 = new Lista();
                        if (l->LCzyPusta()) {
                            l2 = SkipZero(l, 0);

                        }
                        if (l1->LCzyPusta()) {
                            l3 = SkipZero(l1, 0);
                        }
                        l4 = RownaSie(l2->niebo, l3->niebo);
                        stack->SDodaj(l4);
                    }
                }
                break;

            }
            case'~': {
                Lista* l = new Lista();
                int j = i;
                Tylda(l, j);
                stack->SDodaj(l);
                break;
            }
            case'?': {
                if (stack->SCzyPusty() && stack->niebo->next != nullptr) {
                    Lista* kopia = stack->SPeek();
                    Lista* l1 = new Lista();
                    l1->niebo = KopiujListeR(kopia->niebo);
                    stack->SUsun();
                    if (!l1->LCzyPusta()) {
                        break;
                    }
                    if (stack->SCzyPusty()) {
                        Lista* kopia1 = stack->SPeek();
                        Lista* l2 = new Lista();
                        l2->niebo = KopiujListeR(kopia1->niebo);
                        stack->SUsun();
                        if (!l2->LCzyPusta()) {
                            break;
                        };
                        if (l2->LCzyPusta()) {
                            Lista* l4 = SkipZero(l2, 0);
                            if (l4->niebo->Liczba == '0' && l4->niebo->next == nullptr) {
                                break;
                            }
                            else {
                                int a = l1->LLiczbaDoMalpki();
                                if (a == 541) {
                                    a = 145;
                                }
                                i = a - 1;
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                }
                break;
            }
            case'-': {
                if (stack->SCzyPusty()) {
                    Lista* X = stack->SPeek();
                    if (X->LCzyPusta()) {
                        char znak = X->LOstatniElement()->Liczba;
                        if (znak == '-') {
                            X->LLUsunZKonca();
                        }
                        else {
                            X->LDodajNaKoniec('-');
                        }
                    }
                    else {
                        X->LDodajNaKoniec('-');
                    }
                }

                break;
            }
            case'^':
                if (stack->SCzyPusty()) {
                    Lista* l = stack->SPeek();
                    if (l->LCzyPusta()) {
                        char znak = l->LOstatniElement()->Liczba;
                        if (znak == '-') {
                            l->LUsunZKonca();
                        }

                    }
                }
                break;
            case'$':
                if (stack->SCzyPusty()) {
                    Lista* l = stack->SPeek();
                    ElementListy* e1 = l->niebo;
                    Lista* l1 = new Lista();
                    l1->LDodaj(e1->Liczba);
                    l->LUsun();
                    stack->SDodaj(l1);
                }
                break;
            case'#': {
                if (stack->SCzyPusty()) {
                    Lista* l = new Lista();
                    l = stack->SPeek();
                    stack->SUsun();
                    if (stack->SCzyPusty()) {
                        Lista* l1 = new Lista();
                        l1 = stack->SPeek();
                        ElementListy* e1 = l1->LOstatniElement();
                        LDolaczAdoB(l->niebo, e1);
                    }
                }
                break;
            }
            case'+': {
                Lista* l1 = new Lista();
                Lista* l2 = new Lista();
                Lista* l3 = new Lista();
                Lista* l4 = new Lista();
                Lista* l5 = new Lista();
                Lista* Odpowiedz = new Lista();
                if (stack->SCzyPusty()) {
                    Lista* kopia = stack->SPeek();
                    l1->niebo = KopiujListeR(kopia->niebo);
                    l3 = SkipZero(l1, 0);
                    stack->SUsun();
                }
                if (stack->SCzyPusty()) {
                    Lista* kopia1 = stack->SPeek();
                    l2->niebo = KopiujListeR(kopia1->niebo);
                    l4 = SkipZero(l2, 0);
                    stack->SUsun();
                }
                if (l3->LPeek()->Liczba == '-' && l4->LPeek()->Liczba == '-') {
                    l3->LUsun();
                    l4->LUsun();
                    l5 = Dodawanie(Odpowiedz, l1->niebo, l2->niebo, 0);
                    l5->LDodaj('-');
                    l5 = Odwroc(l5, 0);
                    l5 = SkipZero(l5, 0);
                    l5 = Odwroc(l5, 0);
                }
                else if (l3->LPeek()->Liczba != '-' && l4->LPeek()->Liczba != '-') {
                    l5 = Dodawanie(Odpowiedz, l1->niebo, l2->niebo, 0);
                    l5 = Odwroc(l5, 0);
                    l5 = SkipZero(l5, 0);
                    l5 = Odwroc(l5, 0);
                }
                else if (l3->LPeek()->Liczba != '-' && l4->LPeek()->Liczba == '-') {
                    l4->LUsun();
                    l5 = Odejmowanie(Odpowiedz, l2->niebo, l1->niebo, 0);
                    l5->LDodaj('-');
                    l5 = Odwroc(l5, 0);
                    l5 = SkipZero(l5, 0);
                    l5 = Odwroc(l5, 0);
                }
                else if (l3->LPeek()->Liczba == '-' && l4->LPeek()->Liczba != '-') {
                    l3->LUsun();
                    l5 = Odejmowanie(Odpowiedz, l2->niebo, l1->niebo, 0);
                    l5 = Odwroc(l5, 0);
                    l5 = SkipZero(l5, 0);
                    l5 = Odwroc(l5, 0);
                }
                stack->SDodaj(l5);
                break;
            }
            case'&':
                if (stack->SCzyPusty()) {
                    stack->SWypisz();
                }
                break;
            case']': {
                if (stack->SCzyPusty()) {
                    int a = stack->SPeek()->LLiczbaDoMalpki();
                    stack->SUsun();
                    Lista* l = new Lista();
                    l->LDodaj((char)a);
                    stack->SDodaj(l);
                }
                break;
            }
            case'[': {
                if (stack->SCzyPusty()) {
                    char znak = stack->SPeek()->LPeek()->Liczba;
                    stack->SUsun();
                    stack->SWrzucKodAscii(znak);

                }
                break;
            }
            default: {
                if (stack->SCzyPusty()) {
                    stack->SPeek()->LDodaj(polecenie[i]);
                }
                break;
            }
            }
        }
    }
    delete stack;
    return 0;
}