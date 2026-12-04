#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    long long n, ans=0;
    cin >> n;
    vector<int> v(n);
    for(int i = 0; i < n; i++) cin >> v[i];
    for(int i = 1; i < n; i++){
        if(v[i] < v[i-1]) ans += v[i-1] - v[i], v[i] = v[i-1];
    }
    cout << ans << endl;
    return 0;
}