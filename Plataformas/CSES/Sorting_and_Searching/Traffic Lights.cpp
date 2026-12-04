/**
 * Author: Alan Choque / lounger
 * Task: Traffic Lights
 * Date: 6/16/2026 10:02:52 PM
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
    int x, n;
    cin >> x >> n;
    set<int> luces;
    multiset<int> dist;
    luces.insert(0);
    luces.insert(x);
    dist.insert(x);
    fore(i, n){
        int p;
        cin >> p;
        auto der = luces.upper_bound(p);
        int r = *der;
        der--;
        int l = *der;
        dist.erase(dist.find(r - l));
        dist.insert(r - p);
        dist.insert(p - l);
        luces.insert(p);
        cout << *dist.rbegin() << endl;
    }
}
