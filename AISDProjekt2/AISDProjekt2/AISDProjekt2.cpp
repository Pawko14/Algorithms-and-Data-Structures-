#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <climits>
#include<cstdio>

using namespace std;

struct Node {
    int x, y, time;
};

struct Lift {
    int StartX, StartY;
    int EndX, EndY;
    int TravelTime;
    int RunTime;
};

class MinHeap {
    Node* heap;
    int size;
    int capacity;

public:
    explicit MinHeap(int maxSize) {
        heap = new Node[maxSize];
        size = 0;
        capacity = maxSize;
    }

    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void push(const Node& node) {
        int i = size++;
        heap[i] = node;
        while (i > 0 && heap[i].time < heap[(i - 1) / 2].time) {
            Node pom = heap[i];
            heap[i] = heap[(i - 1) / 2];
            heap[(i - 1) / 2] = pom;
            i = (i - 1) / 2;
        }
    }

    Node pop() {
        Node min = heap[0];
        heap[0] = heap[--size];
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < size && heap[left].time < heap[smallest].time) smallest = left;
            if (right < size && heap[right].time < heap[smallest].time) smallest = right;

            if (smallest == i) break;

            Node pom = heap[i];
            heap[i] = heap[smallest];
            heap[smallest] = pom;;
            i = smallest;
        }
        return min;
    }

    bool empty() const {
        return size == 0;
    }

    ~MinHeap() {
        delete[] heap;
    }
};

int main() {
    // Ruchy
    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    int MapWidth, MapHeight;
    int StartX, StartY, EndX, EndY, LiftCount;
    //cin >> MapWidth >> MapHeight >> StartX >> StartY >> EndX >> EndY >> LiftCount;
    scanf("%d %d %d %d %d %d %d", &MapWidth, &MapHeight, &StartX, &StartY, &EndX, &EndY, &LiftCount);

    Lift* lifts = nullptr;
    if (LiftCount > 0) {
        lifts = new Lift[LiftCount];
        for (int i = 0; i < LiftCount; i++) {
            //cin >> lifts[i].StartX >> lifts[i].StartY >> lifts[i].EndX >> lifts[i].EndY >> lifts[i].TravelTime >> lifts[i].RunTime;
            scanf("%d %d %d %d %d %d", &lifts[i].StartX, &lifts[i].StartY,&lifts[i].EndX, &lifts[i].EndY,&lifts[i].TravelTime, &lifts[i].RunTime);
        }
    }

    int** Mapa = new int* [MapHeight];
    int** Fastest = new int* [MapHeight];
    bool** CzyWyciag = new bool* [MapHeight];
    for (int i = 0; i < MapHeight; i++) {
        Mapa[i] = new int[MapWidth];
        Fastest[i] = new int[MapWidth];
        CzyWyciag[i] = new bool[MapWidth];
        for (int j = 0; j < MapWidth; j++) {
            //cin >> Mapa[i][j];
            scanf("%d", &Mapa[i][j]);
            Fastest[i][j] = INT_MAX;
            CzyWyciag[i][j] = false;
        }
    }

    for (int i = 0; i < LiftCount; i++) {
        CzyWyciag[lifts[i].StartY][lifts[i].StartX] = true;
    }

    MinHeap heap(MapWidth * MapHeight * 4);
    heap.push({ StartX, StartY, 0 });
    Fastest[StartY][StartX] = 0;

    while (!heap.empty()) {
        Node curr = heap.pop();
        if (curr.time > Fastest[curr.y][curr.x]) continue;

        for (int i = 0; i < 4; i++) {
            int nx = curr.x + dx[i];
            int ny = curr.y + dy[i];
            if (nx >= 0 && nx < MapWidth && ny >= 0 && ny < MapHeight) {
                int diff = Mapa[ny][nx] - Mapa[curr.y][curr.x];
                int timeCost = diff > 0 ? diff+1 : 1;
                int newTime = curr.time + timeCost;
                if (newTime < Fastest[ny][nx]) {
                    Fastest[ny][nx] = newTime;
                    heap.push({ nx, ny, newTime });
                }
            }
        }
        if (CzyWyciag[curr.y][curr.x] == 1) {
            for (int i = 0; i < LiftCount; i++) {
                if (curr.x == lifts[i].StartX && curr.y == lifts[i].StartY) {
                    int wait = 0;
                    if (curr.time % lifts[i].RunTime != 0) {
                        wait = lifts[i].RunTime - (curr.time % lifts[i].RunTime);
                    }
                    int newTime = curr.time + wait + lifts[i].TravelTime;
                    int lx = lifts[i].EndX;
                    int ly = lifts[i].EndY;
                    if (newTime < Fastest[ly][lx]) {
                        Fastest[ly][lx] = newTime;
                        heap.push({ lx, ly, newTime });
                    }
                }
            }
        }
    }

    //cout << Fastest[EndY][EndX] << endl;
    printf("%d\n", Fastest[EndY][EndX]);

    for (int i = 0; i < MapHeight; i++) {
        delete[] Mapa[i];
        delete[] Fastest[i];
        delete[] CzyWyciag[i];
    }
    delete[] Mapa;
    delete[] Fastest;
    delete[] lifts;
    delete[] CzyWyciag;

    return 0;
}
