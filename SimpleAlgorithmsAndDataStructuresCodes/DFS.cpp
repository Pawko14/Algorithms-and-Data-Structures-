#include <iostream>

using namespace std;

const int dx[4] = {0,1,-1,0};
const int dy[4] = {1,0,0,-1};

void dfs(int x, int y,int** tab,int** odp,int m,int n,bool* ser) {


        if (tab[x][y] == 5) {
                odp[x][y] = 1;
                *ser = true;
        }

        if (*ser == true) {
                return;
        }
                odp[x][y] = 1;
                //cout << x <<" "<< y << " " << tab[x][y] << endl;


        for (int i = 0; i < 4;i++) {
                int nx = x + dy[i];
                int ny = y + dx[i];

                if (nx >= 0 && nx < m && ny >= 0 && ny < n && odp[nx][ny] == 0 && (tab[nx][ny] == 1 || tab[nx][ny] == 5)) {
                        dfs(nx, ny, tab, odp, m, n, ser);
                }
        }

}

int main(){
        int m,n;
        cin >> n >> m;
        int startx, starty;
        int** labirynt = new int* [m];
        int** odpowiedz = new int* [m];
        for (int i = 0; i < m; i++) {
                labirynt[i] = new int[n];
                odpowiedz[i] = new int[n];
                for (int j = 0; j < n; j++) {
                        cin >> labirynt[i][j];
                        odpowiedz[i][j] = 0;
                        if (labirynt[i][j] == 3) {
                                startx = i;
                                starty = j;
                        }
                }
        }

        //for (int i = 0; i < m; i++) {
        //      for (int j = 0; j < n; j++) {
        //              cout << labirynt[i][j];
        //      }
        //      cout << endl;
        //}
        //cout << endl;
        bool ser = 0;

        dfs(startx, starty, labirynt,odpowiedz,m,n,&ser);

        for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                        cout << odpowiedz[i][j] << " ";
                }
                cout << endl;
        }

        for (int i = 0; i < m; i++) {
                delete[] labirynt[i];
                delete[] odpowiedz[i];
        }
                delete[] labirynt;
                delete[] odpowiedz;
}