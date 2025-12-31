#include<iostream>

using namespace std;

int main(){
    int n,v,h;
    char m,o;
    cin >> n >> v >> h >> m >> o;
    if(n%2!=0){
        //cout << "Blad";
        return 0;
    }
    else{
        for(int ver=0;ver<v;ver++)
        {
            for(int i=0;i<n/2-1;i++){
                for(int z=0;z<h;z++){
                    for(int j=0;j<i;j++){
                        cout << o;
                    }
                    cout << "\\";
                        for(int j=0;j<n-2-2*i;j++){
                            cout << o;
                        }
                    cout << "/";
                    for(int j=0;j<i;j++){
                        cout << o;
                    }
                }
                cout << endl;
            } 
            for(int s=0;s<2;s++){
                for(int z=0;z<h;z++){
                    for(int k=0;k<n/2-1;k++){
                        cout << o;
                    }
                    cout << m << m;
                    for(int k=0;k<n/2-1;k++){
                        cout << o;
                    }
                }
                cout << endl;
            }
            for(int i=n/2-2;i>=0;i--){
                for(int z=0;z<h;z++){
                    for(int j=0;j<i;j++){
                        cout << o;
                    }
                    cout << "/";
                        for(int j=0;j<n-2-2*i;j++){
                            cout << o;
                        }
                    cout << "\\";
                    for(int j=0;j<i;j++){
                        cout << o;
                    }
                }
                cout << endl;
            } 
        }
    }
    return 0;
}