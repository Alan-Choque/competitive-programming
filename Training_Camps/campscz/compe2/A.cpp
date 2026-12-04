#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> h(n), izq(n), der(n);

    for(int i = 0; i < n; i++) cin >> h[i];

    izq[0] = h[0];
    for(int i = 1; i < n; i++) izq[i] = max(izq[i - 1], h[i]);

    der[n - 1] = h[n - 1];
    for(int i = n - 2; i >= 0; i--) der[i] = max(der[i + 1], h[i]);

    for(int i = 0; i < n; i++){
        if(i) cout << ' ';
        cout << min(izq[i], der[i]) + 1;
    }
    cout << '\n';

    return 0;
}
