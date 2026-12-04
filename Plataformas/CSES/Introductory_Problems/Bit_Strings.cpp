#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int ans = 1;
    for ( int i  = 0; i < n ; i++){
        ans = (2 * ans) % MOD;
    }
    cout << ans << endl;
    return 0;
}