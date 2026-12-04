#include<bits/stdc++.h>

using namespace std;

int main(){
    int n, c;
    cin >> n >> c;
    vector<int> tipos(c);
    vector<char> x(c), y(c);
    for(int i = 0; i < c; i++){
        cin >> tipos[i] >> x[i] >> y[i];
    }
    string fila = "";
    for(int i = 0; i < n; i++){
        fila += (char)('A' + i);
    }
    long long cont = 0;
    do{
        bool flag = true;
        for(int i = 0; i < c; i++){
            int posX = fila.find(x[i]);
            int posY = fila.find(y[i]);
            if(tipos[i] == 1 && posX >= posY) flag = false;
            if(tipos[i] == 2 && posX <= posY) flag = false;
            if(tipos[i] == 3 && abs(posX - posY) == 1) flag = false;
            if(!flag) break;
        }
        if(flag) cont++;
    }while(next_permutation(fila.begin(), fila.end()));
    cout << cont << endl;
    return 0;
}