#include<bits/stdc++.h>
using namespace std;

int main(){
    int N, M;
    cin >> N >> M;
    vector<pair<int, int>> aristas(M);
    for(int i = 0; i < M; i++){
        cin >> aristas[i].first >> aristas[i].second;
    }
    vector<pair<int, int>> ord = aristas;
    sort(ord.begin(), ord.end());
    vector<int> cc(N + 1, 0);
    for(auto [u, v] : aristas){
        if(!binary_search(ord.begin(), ord.end(), make_pair(v, u))){
            cc[v]++;
        }
    }
    int mejor = 1;
    for(int i = 2; i <= N; i++){
        if(cc[i] > cc[mejor]){
            mejor = i;
        }
    }
    cout << mejor << " " << cc[mejor] << endl;
    return 0;
}
