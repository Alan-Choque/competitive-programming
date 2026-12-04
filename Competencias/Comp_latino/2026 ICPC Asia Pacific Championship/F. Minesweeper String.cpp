/**
 * Author: Alan Choque / zoryn
 * Task: F. Minesweeper String
 * Date: 3/7/2026 10:41:11 PM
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
#define SIZE(v) (int)v.size();

const int MOD = 998244353;
uint64_t A[8015], B[4][80015];
uint64_t shA[8015], shB[4][8015];
int H[500005];

int power(int a, int b){
    int r = 1;
    for(; b; b >>=1, a = 1LL *a * a % MOD)
        if(b&1) r = 1LL * r * a %MOD;
    return r;
}

void ntt(vi& a, bool inv){
    int  n = SIZE(a);
    for(int i = 1, j = 0; i < n; i++){
        int bit = n >> 1;
        for(; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if(i < j) swap(a[i], a[j]);
    }
    for(int len = 2; len <= n; len <<= 1){
        int wlen = power(3, (MOD - 1) / len);
        if(inv) wlen = power(wlen, MOD - 2);
        for(int i = 0; i < n ; i+=len){
            int w = 1;
            fore(j, len / 2){
                int u = a [i + j], v = 1LL * a[i+j+len/2] * w & MOD;
                a[i + j] = u + v < MOD ? u + v : u +v - MOD;
                a[i + j + len/2] = u - v >= 0 ? u - v : u - v +MOD;
                w = 1LL * w *wlen%MOD;
            }
        }
    }
    if(inv){
        int n_inv = power(n, MOD - 2);
        for(int &x : a) x = 1LL * x * n_inv & MOD;
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    return 0;
    vi A(n) , B(n);
    fore(i , n){
        if(s[i] == '0') B[i] = 1;
        else A[i] = s[i] - '0';
    }
    int sz = 1;
    while(sz < 2 * n) sz <<= 1;
    vi Ar(sz), Bp(sz), Br(sz), Ap(sz);
    fore(i , n){
        Ar[n - 1 -i] = A[i];
        Bp[i] = B[i];
        Br[n - 1 -i] = B[i];
        Ap[i] = A[i];
    }
    ntt(Ar, 0); ntt(Bp, 0); ntt(Br, 0); ntt(Ap, 0);
    vi P1(sz), P2(sz);
    fore(i, sz){
        P1[i] = 1LL*Ar[i]*Bp[i]%MOD;
        P2[i] = 1LL*Br[i]*Ap[i]%MOD;
    }
    ntt(P1, 1); ntt(P2, 1);
    vl H(n , 0), f(n + 1, 0);
    ll totH = 0;
    fore(i , n - 1){
        if(s[i] == '0' && s[i + 1] != '0') H[i] = s[i + 1] - '0';
        else if(s[i] != '0' && s[i + 1] == '0') H[i] = s[i] - '0';
        totH += H[i];
    }
    for(int w = 1; w<= n; w++){
        ll ch = totH;
        for(int j = w - 1; j <n - 1; j +=w) ch -= H[j];
        f[w] = ch + P1[w + n - 1] + P2[w + n - 1];
    }
    sort(f.begin() + 1, f.end(), greater<ll>());
    cout << f[k] << endl;
    return 0;
}
