/**
 * Author: Alan Choque / zoryn
 * Task: J. Worldwide Playlist
 * Date: 3/7/2026 10:18:19 PM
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

int n, d;
vi a, b, P, posB;

int eval(int i){
    if(i < 1 || i >= n) return 0;
    return P[b[i]] > P[b[i + 1]] ? 1 : 0;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> d;
    a.resize(n + 1);
    b.resize(n + 1);
    P.resize(n + 1);
    posB.resize(n + 1);
    for(int i = 1;i <= n; i++){
        cin >> a[i];
        P[a[i]] = i - 1;
    }
    for(int i = 1; i <= n; i++){
        cin >> b[i];
        posB[b[i]] = i;
    }
    ll C = 0;
    for(int i = 1; i < n; i++) C += eval(i);
    auto res = [&](){
        return (ll)P[b[n]] - n + 1 + (ll)n * C;
    };
    cout << res() << endl;
    fore(i, d - 1){
        int tipo, x, y;
        cin >> tipo >> x >> y;
        if(tipo == 1){
            int s1 = a[x], s2 = a[y];
            int p1 = posB[s1], p2 = posB[s2];
            set<int> afectado = {p1 - 1, p1, p2 - 1, p2};
            for(int idx : afectado) C -= eval(idx);
            swap(a[x], a[y]);
            P[s1] = y - 1;
            P[s2] = x - 1;
            for(int idx : afectado) C += eval(idx);
        }else{
            set<int> afectado = {x - 1, x,y -1, y};
            for(int idx : afectado) C-=eval(idx);
            swap(b[x], b[y]);
            posB[b[x]] = x;
            posB[b[y]] = y;
            for(int idx : afectado) C += eval(idx);
        }
        cout << res() << endl;
    }
}
