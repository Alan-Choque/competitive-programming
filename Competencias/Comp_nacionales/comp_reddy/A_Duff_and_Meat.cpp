#include<bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    long long total = 0;
    int minimo = 100001; 
    for (int i = 0; i < n; ++i) {
        int a, p;
        cin >> a >> p;
        minimo = min(minimo, p);
        // anadir el costo del dia actual de la comida con el precio mas barato
        total += a * minimo;
    }
    cout << total << endl;
    return 0;
}
