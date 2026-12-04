#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    for(int mask = 0; mask < (1 << n); mask++){
        int suma = 0;

        for(int i = 0; i < n; i++){
            if(mask & (1 << i)) suma += a[i];
            else suma -= a[i];
        }

        suma %= 360;
        if(suma < 0) suma += 360;

        if(suma == 0){
            cout << "YES\n";
            return 0;
        }
    }

    cout << "NO\n";
    return 0;
}
