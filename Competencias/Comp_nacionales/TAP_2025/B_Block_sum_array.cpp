#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

// potencias modulares
long long modpow(long long a, long long e){
    long long r = 1 % MOD;
    a %= MOD;
    while(e){
        if(e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}
long long modinv(long long a){ return modpow(a, MOD-2); }

// C(n,k) con n grande (hasta ~1e12) y k <= 2e5 bajo MOD primo
// usa producto numerador de k términos consecutivos y 1/(k!) mod.
long long nCk_large(long long n, int k, const vector<long long>& fact, const vector<long long>& invfact){
    if(k < 0 || n < 0 || k > n) return 0;
    // usar k pequeño
    k = min<long long>(k, n - k);
    long long num = 1;
    // multiplicar (n-k+1)(n-k+2)...(n)
    for(long long i = 1; i <= k; ++i){
        long long term = ( (n - k + i) % MOD + MOD ) % MOD;
        num = (num * term) % MOD;
    }
    long long den = fact[k];
    return num * invfact[k] % MOD;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if(!(cin >> N >> K)) return 0;
    int M = N - K + 1;

    vector<long long> B(M);
    for(int i = 0; i < M; ++i) cin >> B[i];

    // deltas d[i] = B[i+1] - B[i], i = 0..M-2
    vector<long long> d(max(0, M-1));
    for(int i = 0; i + 1 < M; ++i) d[i] = B[i+1] - B[i];

    // para cada clase r = 0..K-1, calcular L_r
    vector<long long> L(K, 0);
    for(int r = 0; r < K; ++r){
        long long cur = 0;
        long long mn = 0;
        // índices de d que pertenecen a la clase r: i = r, r+K, r+2K, ... <= M-2
        for(int i = r; i < (int)d.size(); i += K){
            cur += d[i];
            if(cur < mn) mn = cur;
        }
        L[r] = -mn; // mínimo prefijo negado
    }

    long long sumL = 0;
    for(int r = 0; r < K; ++r){
        sumL += L[r];
        if(sumL > (long long)4e18) sumL %= MOD; // evitar overflow extremo (no necesario estrictamente)
    }

    long long S = B[0] - sumL;
    if(S < 0){
        cout << 0 << '\n';
        return 0;
    }

    // Precomputar factoriales sólo hasta K-1
    int ksmall = K - 1;
    vector<long long> fact(ksmall + 1, 1), invfact(ksmall + 1, 1);
    for(int i = 1; i <= ksmall; ++i) fact[i] = fact[i-1] * i % MOD;
    invfact[ksmall] = modinv(fact[ksmall]);
    for(int i = ksmall - 1; i >= 0; --i) invfact[i] = invfact[i+1] * (i+1) % MOD;

    // respuesta = C(S + K - 1, K - 1)
    long long n_comb = S + (long long)K - 1;
    long long ans = nCk_large(n_comb, ksmall, fact, invfact);
    cout << ans % MOD << '\n';
    return 0;
}
