/**
 * Author: Alan Choque / zoryn
 * Task: B. Booksort
 * Date: 3/7/2026 12:58:59 PM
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
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N;
    cin >> N;
    vi a(N);
    ll suma = 0;
    fore(i, N){
        cin >> a[i];
        suma += a[i];
    }
    vii ops;
    while(true){
        vi ord(N);
        iota(all(ord), 0);
        sort(all(ord), [&](int x, int y){
                if(a[x] != a[y]) return a[x] < a[y];
                return x < y;
                });
        int menor = a[ord[0]];
        int maximo = a[ord[N - 1]];
        if(maximo - menor <= 1) break;
        fore(t, N / 2){
            int i = ord[t];
            int j = ord[N - 1 -t];
            int s = a[i] + a[j];
            ops.pb({i + 1, j  +1});
            a[i] = s / 2;
            a[j] = (s + 1) / 2;
        }
    }
    ll q = suma / N;
    int r = (int)suma % N;
    vi malIzq, malDer;
    for(int i = 0; i < N - r; i++){
        if(a[i] == q + 1) malIzq.pb(i);
    }
    for(int i = N - r; i < N; i++){
        if(a[i] == q) malDer.pb(i);
    }
    for(int k = 0; k < SIZE(malIzq); k++){
        int i = malIzq[k];
        int j = malDer[k];
        ops.pb({i + 1, j + 1});
        a[i] = (int)q;
        a[j] = (int)(q + 1);
    }
    cout << SIZE(ops) << endl;
    for(auto &p : ops){
        cout << p.ff << ' ' << p.ss << endl;
    }
    return 0;
}
