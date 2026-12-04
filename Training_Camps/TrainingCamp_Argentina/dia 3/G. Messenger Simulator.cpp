/**
 * Author: Alan Choque / lounger
 * Task: G. Messenger Simulator
 * Date: 7/22/2026 4:25:27 PM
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
#define out(v) for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

struct Fenwick{
    int n;
    vi bit;
    Fenwick(int n) : n(n), bit(n + 1, 0){}
    void update(int i, int valor){
        while(i <= n){
            bit[i] += valor;
            i += i & -i;
        }
    }
    int query(int i){
        int suma = 0;
        while(i > 0){
            suma += bit[i];
            i -= i & -i;
        }
        return suma;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vi mensajes(m);
    in(mensajes);
    vi pos(n + 1);
    vi mini(n + 1);
    vi maxi(n + 1);
    Fenwick fw(n + m + 5);
    for(int i = 1; i<=n;i++){
        pos[i] = m + i;
        mini[i] = i;
        maxi[i] = i;
        fw.update(pos[i], 1);
    }
    for(int i = 1; i <= m; i++){
        int amig = mensajes[i - 1];
        mini[amig] = 1;
        int posicur = fw.query(pos[amig]);
        maxi[amig] = max(maxi[amig], posicur);
        fw.update(pos[amig], -1);
        pos[amig] = m - i + 1;
        fw.update(pos[amig], 1);
    }
    for(int i = 1; i<=n;i++){
        int posfin = fw.query(pos[i]);
        maxi[i] = max(maxi[i], posfin);
        cout << mini[i] << " " << maxi[i] << endl;
    }
}
