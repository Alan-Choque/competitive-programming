/**
 * Author: Alan Choque / zoryn
 * Task: I. Growth Factor
 * Date: 3/8/2026 1:29:04 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define pb push_back
#define mp make_pair
#define ff first
#define ss second
#define vi vector<int>
#define vl vector<ll>
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vii vector<pii>
#define vll vector<pll>
#define vvi vector<vi>
#define vvl vector<vl>
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

const int MOD = 998244353;
const int MAXA = 200005;
const int MAXN = 1000005;

int dp[MAXA];
int primes[MAXA];
int prime_cnt = 0;
bool is_prime[MAXA];

long long fact[MAXN];
long long invFact[MAXN];

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

long long modInverse(long long n) {
    return power(n, MOD - 2);
}

void precompute() {
    fact[0] = 1;
    invFact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invFact[MAXN - 1] = modInverse(fact[MAXN - 1]);
    for (int i = MAXN - 2; i >= 1; i--) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

void sieve() {
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = is_prime[1] = false;
    for (int p = 2; p < MAXA; p++) {
        if (is_prime[p]) {
            primes[prime_cnt++] = p;
            for (int i = 2 * p; i < MAXA; i += p)
                is_prime[i] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    sieve();
    precompute();
    int n;
    cin >> n;
    vi a(n);
    fore(i, n) cin >> a[i];
    vi b(n);
    b[n-1] = a[n-1];
    for (int i = n - 2; i >= 0; i--) {
        b[i] = min(a[i], b[i+1]);
    }
    for (int x = 1; x <= b[0]; x++) {
        dp[x] = 1;
    }
    int i = 1;
    while (i < n) {
        int L = b[i];
        int j = i;
        while (j < n && b[j] == L) j++;
        int K = j - i; 
        if (K == 1) {
            for(int p_idx = 0; p_idx < prime_cnt; p_idx++) {
                int p = primes[p_idx];
                if (p > L) break;
                int max_x = L / p;
                for (int x = 1; x <= max_x; x++) {
                    int val = dp[x];
                    if (!val) continue; 
                    int nxt = dp[x * p] + val;
                    if (nxt >= MOD) nxt -= MOD;
                    dp[x * p] = nxt;
                }
            }
        } else {
            long long C[25];
            for (int d = 0; d < 20; d++) {
                C[d] = nCr(K + d - 1, d);
            }
            for(int p_idx = 0; p_idx < prime_cnt; p_idx++) {
                int p = primes[p_idx];
                if (p > L) break;
                int max_start = L / p;
                for (int x = 1; x <= max_start; x++) {
                    if (x % p == 0) continue; 
                    int m = 0;
                    long long curr = x;
                    int vals[25]; 
                    vals[0] = dp[curr];
                    while (curr * p <= L) {
                        curr *= p;
                        m++;
                        vals[m] = dp[curr];
                    }
                    curr = x;
                    for (int step = 1; step <= m; step++) {
                        curr *= p;
                        long long sum = 0;
                        for (int c = 0; c <= step; c++) {
                            sum = (sum + 1LL * vals[c] * C[step - c]) % MOD;
                        }
                        dp[curr] = sum;
                    }
                }
            }
        }
        i = j;
    }
    int ans = 0;
    for (int x = 1; x <= b[n-1]; x++) {
        ans += dp[x];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << "\n";
    return 0;
}
