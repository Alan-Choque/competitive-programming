/**
 * Author: Alan Choque / lounger
 * Task: L. Leaving Auction
 * Date: 7/29/2026 2:03:03 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <functional>
#include <queue>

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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vector<vii> pujas(n + 1);
    set<pii> activos;
    fore(i, n){
        int id, valor;
        cin >> id >> valor;
        pujas[id].pb({i, valor});
    }
    for(int id = 1; id <= n; id++){
        if(!pujas[id].empty()){
            activos.insert({pujas[id].back().ff, id});
        }
    }
    int q;
    cin >> q;
    while(q--){
        int k;
        cin >> k;
        vi ausentes(k);
        for(auto &id : ausentes){
            cin >> id;
            if(!pujas[id].empty()){
                activos.erase({pujas[id].back().ff, id});
            }
        }
        if(activos.empty()){
            cout << "0 0\n";
        }
        else{
            auto it = prev(activos.end());
            int ganador = it->ss;
            int limite = -1;
            if(it != activos.begin()){
                limite = prev(it)->ff;
            }
            auto pos = upper_bound(all(pujas[ganador]),mp(limite, INT_MAX));
            cout << ganador << ' ' << pos->ss << '\n';
        }
        for(int id : ausentes){
            if(!pujas[id].empty()){
                activos.insert({pujas[id].back().ff, id});
            }
        }
    }
}
