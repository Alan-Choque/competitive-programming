// #include<bits/stdc++.h>
// using namespace std;

// int main(){
//     int n , m;
//     cin >> n >> m;
//     vector<vector<char>> grafo(n, vector<char>(m));
//     for(int i = 0 ; i < n ; i++){
//         for(int j = 0 ; j < m ; j++){
//             cin >> grafo[i][j];
//         }
//     }
//     bool flag = false;
//     for(int i = 0 ; i < n; i++){
//         for(int j =  1; i < m - 1; j++){
//             if((grafo[i][j - 1] == 'S' && grafo[i][j + 1] == 'W') || (grafo[i][j] == 'S' && grafo[i][j - 1] == 'W')){
//                 flag = true;
//                 cout << "No\n";
//                 return 0;
//             }
//         }
//     }
//     cout << "Yes\n";
//     for(int i = 0; i < n ; i++){
//         for(int j = 0; j < m ; j++){
//             if(grafo[i][j] == '.'){
//                 grafo[i][j] = 'D';
//             }
//             cout << grafo[i][j] << " ";
//         }
//         cout << endl;
//     }
//     return 0;
// }

#include<bits/stdc++.h>

using namespace std;

int maain(){
    int n, m;
    cin >> n >> m;
    vector<int> grafo(n);
    for(int &i : grafo){
        cin >> i;
    }
    while(m--){
        int k, v;
        cin >> k >> v;
        
    }
}