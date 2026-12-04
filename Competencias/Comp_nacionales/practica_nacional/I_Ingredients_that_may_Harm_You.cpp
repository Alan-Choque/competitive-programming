#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9+7;
const int MAXV = 1e6+5;

int spf[MAXV];
int pow2[100005];
unordered_map<int,int> cnt;
void build_spf() {
    for (int i = 2; i < MAXV; i++) {
        if (spf[i] == 0) {
            for (int j = i; j < MAXV; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
}
vector<int> factorize(int n) {
    vector<int> primes;
    while (n > 1) {
        int p = spf[n];
        primes.push_back(p);
        while (n % p == 0) n /= p;
    }
    sort(primes.begin(), primes.end());
    primes.erase(unique(primes.begin(), primes.end()), primes.end());
    return primes;
}
int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    build_spf();
    int N;
    cin >> N;
    vector<int> V(N);
    for(int i=0;i<N;i++) cin >> V[i];
    pow2[0] = 1;
    for(int i=1;i<=N;i++) pow2[i] = (2LL * pow2[i-1]) % MOD;
    for(int val : V){
        vector<int> primes = factorize(val);
        int sz = primes.size();
        for(int mask=1; mask < (1<<sz); mask++){
            long long prod = 1;
            for(int j=0;j<sz;j++){
                if(mask & (1<<j)) prod *= primes[j];
            }
            cnt[prod]++;
        }
    }
    int Q;
    cin >> Q;
    while(Q--){
        int X;
        cin >> X;
        vector<int> primes = factorize(X);
        int sz = primes.size();
        int forbidden = 0;
        for(int mask=1; mask < (1<<sz); mask++){
            long long prod = 1;
            int bits = 0;
            for(int j=0;j<sz;j++){
                if(mask & (1<<j)){
                    prod *= primes[j];
                    bits++;
                }
            }
            if(cnt.count(prod)){
                if(bits % 2) forbidden += cnt[prod];
                else forbidden -= cnt[prod];
            }
        }
        int safe = N - forbidden;
        cout << pow2[safe] << "\n";
    }

    return 0;
}
