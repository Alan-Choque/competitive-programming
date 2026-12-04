/**
 * Author: Alan Choque / zoryn
 * Task: A. Ants on a Ring
 * Date: 3/7/2026 2:19:57 PM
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
#define in(v) for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

ll floordiv(ll a , ll b){
    if(a >= 0) return a / b;
    return -((-a + b - 1) / b);
}


ll topdiv(ll a, ll b){
    if(a >= 0) return (a + b - 1) / b;
    return -((-a) / b);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N;
    ll L;
    cin >> N >> L;
    vl A(N), B(N);
    in(A);
    in(B);
    vector<pair<ll, int>> ini, fin;
    ini.reserve(N);
    fin.reserve(N);
    fore(i, N){
        ini.pb({A[i], i});
        fin.pb({B[i], i});
    }
    sort(all(ini));
    sort(all(fin));
    vi ordIni(N), ordFin(N), posFin(N);
    vl a(N), p(N);
    fore(i ,N){
        ordIni[i] = ini[i].ss;
        a[i] = ini[i].ff;
        ordFin[i] = fin[i].ss;
        p[i] = fin[i].ff;
    }
    fore(i, N){
        posFin[ordFin[i]] = i;
    }
    int sh = posFin[ordIni[0]];
    fore(i, N){
        if(posFin[ordIni[i]] != (i + sh) % N){
            cout << "*\n";
            return 0;
        }
    }
    vl base(N);
    fore(i, N){
        int idx = i + sh;
        base[i] = p[idx % N] + (idx >= N ? L : 0LL);
    }
    auto puede = [&](ll t) -> bool{
        ll lok = -(ll)4e18;
        ll hik = (ll)4e18;
        fore(i , N){
            ll lo = topdiv(a[i] - base[i] - t, L);
            ll hi = floordiv(a[i] - base[i] + t, L);
            lok = max(lok, lo);
            hik = min(hik, hi);
            if(lok > hik) return false;
        }
        return true;
    };
    ll lo = 0, hi = L;
    while(lo < hi){
        ll mid = (lo + hi) >> 1;
        if(puede(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << endl;
    return 0;
}
