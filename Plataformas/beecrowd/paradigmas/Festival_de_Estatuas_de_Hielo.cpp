#include<bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    while(n--){
        int  t, m;
        cin >> t >> m;
        int res = 0;
        vector<int> v(t);
        for(int i = 0; i < t; i++){
            cin >> v[i];
        }
        sort(v.begin(), v.end());
        for(int i = t - 1; i >= 0; i--){
            res += m / v[i];
            m = m % v[i];
        }
        cout << res << endl;
    }
}