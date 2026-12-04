#include<bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    string s;
    bool l = true;
    while(cin >> s){
        if(!l) cout << endl;
        vector<pair<int, int>> h;
        vector<int> v(200, 0);
        for(int i = 1; i <= s.size(); i++){
            v[s[i - 1]]++;
        }
        for(int i = 32; i < 129; i++){
            if(v[i] != 0){
                h.push_back(make_pair(v[i], -i));
            }
                
        }
        sort(h.begin(), h.end());
        for(int i = 0; i < h.size(); i++){
            cout << -h[i].second << " " << h[i].first << endl;
        }
        l = false;
    }
    return 0;
}