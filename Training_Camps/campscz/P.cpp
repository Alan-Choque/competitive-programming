#include<bits/stdc++.h>

using namespace std;

vector<int> s[1000005];

void criba(int num){
    for(int i = 2; i <= num; i++){
        if(s[i].empty()){
            for(int j = i; j <= num; j+=i){
                int temp = j;
                while(temp % i == 0){
                    s[j].push_back(i);
                    temp /= i;
                }
            }
        }
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, Q;
    cin >> N >> Q;
    criba(N);
    int maxl = 0;
    for(int i = 1; i <=N; i++){
        if(s[i].size() > maxl){
            maxl = s[i].size();
        }
    }
    vector<int> idx(N);
    for(int i = 0; i < N; i++){
        idx[i] = i + 1;
    }
    vector<vector<int>> b(N + 2);
    //jiii
    for(int i = maxl - 1; i >= 0; i--){
        for(int j = 0; j <= N; j++) {
            b[j].clear();
        }
        for(int j : idx){
            int v = (i < (int)s[j].size() ? s[j][i] : 0);
            b[v].push_back(j);
        }
        int act = 0;
        for(int j = 0; j <= N; j++){
            for(int k : b[j]){
                idx[act++] = k;
            }
        }
    }
    while(Q--){
        int x;
        cin >> x;
        cout << idx[x - 1] << endl;
    }
    return 0;
}

