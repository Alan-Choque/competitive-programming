#include <bits/stdc++.h>
using namespace std;
using ll = long long;


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n;
    cin >> n;
    int mayor = 0;
    while(n--){
        string s;
        cin >> s;
        if(s == "/"){
            cout << (mayor / 10 + 1) * 10 << endl;
        }else{
            int L = stoi(s);
            mayor = max(mayor, L);
            cout << L << endl;
        }
    }
    return 0;
}
