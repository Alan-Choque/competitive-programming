#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int ans = 0;
    for ( int i =  5; i <= n; i*=5){
        ans += n / i;
    } 
    cout << ans << endl;
    return 0;
}