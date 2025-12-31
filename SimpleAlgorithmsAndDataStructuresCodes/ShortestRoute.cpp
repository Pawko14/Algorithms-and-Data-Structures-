#include<iostream>
#include<queue>
#include<climits>

using namespace std;

struct Node {
        int x, y;
};

struct Kolejka {
        Node* pozycja;
        int capacity;
        int size;
        int start;
        int koniec;

        Kolejka(int x) {
                this->capacity = x;
                this->size = 0;
                this->start = 0;
                this->koniec = -1;
                this->pozycja = new Node[x];
        }

        bool isEmpty() {
                return size == 0;
        }

        void push(Node x) {
                pozycja[size++] = x;
        }

        Node pop() {
                return pozycja[start++];
        }
};

const int dx[4] = { 0,1,0,-1 };
const int dy[4] = { 1,0,-1,0 };

void Najkrotsza(int X,int Y,int startX,int startY,int** tab,int** Najkr,bool** Visited,int** odp) {
        Kolejka kolejka = Kolejka(X * Y * 4);
        Visited[startY][startX] = 1;
        Najkr[startY][startX] = 0;
        kolejka.push({ startX,startY });

        bool ser = 0;
        int endX=-1, endY=-1,endTime=-1;

        while (!kolejka.isEmpty()) {
                
                Node mn = kolejka.pop();
                if (ser) break;

                for (int i = 0; i < 4;i++) {
                        int px = mn.x + dx[i];
                        int py = mn.y + dy[i];
                        if (px >= 0 && px < X && py >= 0 && py < Y && tab[py][px] != 0 && Visited[py][px] == 0 && Najkr[py][px] > Najkr[mn.y][mn.x] + 1) {
                                if (tab[py][px] == 5) {
                                        ser = 1;
                                        endX = px;
                                        endY = py;
                                        endTime = Najkr[mn.y][mn.x] + 1;
                                }
                                Visited[py][px] = 1;
                                Najkr[py][px] = Najkr[mn.y][mn.x] + 1;
                                kolejka.push({ px,py });
                        }
                }
        }

        //cout << endl;
        //for (int i = 0; i < Y; i++) {
        //      for (int j = 0;j< X; j++) {
        //              if (Najkr[j][i] == INT_MAX) {
        //                      cout << '0' << " ";
        //              }
        //              else {
        //              cout << Najkr[j][i] << " ";
        //              }
        //      }
        //      cout << endl;
        //}

        odp[endY][endX] = 1;
        while (Najkr[endY][endX] != 0) {
                for (int i = 0; i < 4;i++) {
                        int px = endX + dx[i];
                        int py = endY + dy[i];
                        if (Najkr[py][px] + 1 == Najkr[endY][endX]) {
                                endX = px;
                                endY = py;
                                odp[endY][endX] = 1;
                        }
                }
        }
        cout << endl;
        for (int i = 0; i < Y; i++) {
                for (int j = 0;j< X; j++) {
                        cout << odp[i][j] << " ";
                }
                cout << endl;
        }
}

int main() {
        int X, Y;
        cin >> X >> Y;

        int startX=-1, startY=-1;

        int** tab = new int* [Y];
        int** Najkr = new int* [Y];
        int** odp = new int* [Y];
        bool** Visited = new bool* [Y];

        for (int i = 0; i < Y;i++) {
                tab[i] = new int[X];
                odp[i] = new int[X];
                Najkr[i] = new int[X];
                Visited[i] = new bool[X];
        }

        for (int i = 0; i < Y; i++) {
                for (int j = 0; j < X;j++) {
                        cin >> tab[i][j];
                        if (tab[i][j] == 3) {
                                startX = j;
                                startY = i;
                        }
                        Najkr[i][j] = INT_MAX;
                        Visited[i][j] = 0;
                        odp[i][j] = 0;
                }
        }

        Najkrotsza(X,Y,startX,startY,tab,Najkr,Visited,odp);

        for (int i = 0; i < Y;i++) {
                delete tab[i];
                delete Najkr[i];
                delete odp[i];
                delete Visited[i];
        }

        delete[] tab;
        delete[] odp;
        delete[] Najkr;
        delete[] Visited;
}