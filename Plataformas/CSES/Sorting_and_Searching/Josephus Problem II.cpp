/**
 * Author: Alan Choque / lounger
 * Task: Josephus Problem II
 * Date: 6/19/2026 9:58:33 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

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

typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >>n >> k;
    ordered_set s;
    for(int i = 1; i <= n; i++){
        s.insert(i);
    }
    ll idx = 0;
    while(!s.empty()){
        ll tam = SIZE(s);
        idx = (idx + k) % tam;
        auto it = s.find_by_order(idx);
        cout << *it << endl;
        s.erase(it);
    }
    cout << endl;

}
