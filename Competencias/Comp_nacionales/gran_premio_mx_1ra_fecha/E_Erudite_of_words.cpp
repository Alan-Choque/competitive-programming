#include<bits/stdc++.h>

using namespace std;
const int MOD = 1e9 + 7;
int factorial(int n){
    if(n == 0) return 1;
    return n * factorial(n - 1);
}

int main(){
    int n, m, k;
    cin >> n >> m >> k;
    int ans = 0;
    for(int i = 1; i <= n - 1; i++){
        ans = ans + (factorial(n) / (factorial(n - i)* factorial(i))) % MOD;
    }
    // ans = (factorial(n) / (factorial(n - k)* factorial(k))) % MOD;
    cout << ans << endl;
}