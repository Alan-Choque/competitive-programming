/**
 * Author: Alan Choque / lounger
 * Task: B. Airport
 * Date: 3/16/2026 10:11:51 AM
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
    int n, m;
    cin >> n >> m;
    priority_queue<int> a;
    priority_queue<int, vi, greater<int>> b;
    fore(i, m){
        int x;
        cin >> x;
        a.push(x);
        b.push(x);
    }
    int mx = 0, mn = 0;
    fore(i, n){
        if(!a.empty()){
            int topa = a.top();
            a.pop();
            mx += topa;
            if(topa - 1 > 0){
                a.push(topa - 1);
            }
        }
        if(!b.empty()){
            int topb = b.top();
            b.pop();
            mn += topb;
            if(topb - 1 > 0){
                b.push(topb - 1);
            }
        }
    }
    cout << mx << " " << mn << endl;
    return 0;
}
