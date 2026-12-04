/**
 * Author: Alan Choque / lounger
 * Task: Movie Festival II
 * Date: 6/29/2026 5:52:30 PM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    vii v(n);
    fore(i, n){
        cin >> v[i].ss >> v[i].ff;
    }
    sort(all(v));
    multiset<int> ms;
    fore(i, k){
        ms.insert(0);
    }
    int res = 0;
    fore(i, n){
        int fin = v[i].ff;
        int inicio = v[i].ss;
        auto it = ms.upper_bound(inicio);
        if(it == ms.begin()){
            continue;
        }
        it--;
        ms.erase(it);
        ms.insert(fin);
        res++;
    }
    cout << res << '\n';
}
