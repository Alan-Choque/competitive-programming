#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    vector<long long> c(k), p(k);

    for(int i = 0; i < k; i++) cin >> c[i];
    for(int i = 0; i < k; i++) cin >> p[i];

    __int128 sumaP = 0, sumaC = 0;

    for(int i = 0; i < k; i++){
        sumaP += p[i];
        sumaC += c[i];
    }

    auto ok = [&](long long x){
        __int128 disp = 0;

        for(int i = 0; i < k; i++){
            disp += p[i];
            __int128 nec = (__int128)c[i] * x;

            if(disp < nec) return false;
            disp -= nec;
        }

        return true;
    };

    long long l = 0;
    long long r = (long long)(sumaP / sumaC) + 1;

    while(l + 1 < r){
        long long m = l + (r - l) / 2;

        if(ok(m)) l = m;
        else r = m;
    }

    cout << l << '\n';

    return 0;
}
