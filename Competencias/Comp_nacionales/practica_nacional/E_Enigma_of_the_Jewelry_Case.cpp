#include<bits/stdc++.h>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    vector<vector<int>> jewelry(n, vector<int>(n));
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> jewelry[i][j];
        }
    }
    int minimo = jewelry[0][0], rotation = 0;
    // O(n^2)
    // for (const auto& fila : jewelry) {
    //     for (int elemento : fila) {
    //         minimo = min(minimo, elemento);
    //     }
    // }
    // if(minimo == jewelry[0][0]) cout << 0 << endl;
    // else if(minimo == jewelry[0][n-1]) cout << 1 << endl;
    // else if(minimo == jewelry[n-1][n-1]) cout << 2 << endl;
    // else cout << 3 << endl;
    
    // O(1)
    if(jewelry[0][n-1] < minimo ){
        minimo = jewelry[0][n-1];
        rotation = 1;
    }
    if(jewelry[n-1][n-1] < minimo){
        minimo = jewelry[n-1][n-1];
        rotation = 2;
    }
    if(jewelry[n-1][0] < minimo){
        minimo = jewelry[n-1][0];
        rotation = 3;
    }
    cout << rotation << endl;
    return 0;
}