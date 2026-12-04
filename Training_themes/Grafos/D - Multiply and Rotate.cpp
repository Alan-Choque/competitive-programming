/**
 * Author: Alan Choque / lounger
 * Task: D - Multiply and Rotate
 * Date: 9/16/2026 8:40:10 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <string>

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
    ll a, n;
    cin >> a >> n;
    queue<int> q;
    q.push(1);
    ll LIM = 1;
    while(LIM <= n){
        LIM *= 10;
    }
    vl dist(LIM, -1);
    dist[1] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        ll op1 = a * u;
        if(u == n) break;
        if(u >= 10 && u % 10 != 0){
            string s = to_string(u);
            s.insert(0, 1, s[SIZE(s) - 1]);
            s.erase(SIZE(s) - 1, 1);
            ll x = stol(s);
            if(x < LIM && dist[x] == -1){
                dist[x] = dist[u] + 1;
                q.push(x);
            }
        }
        if(op1 < LIM && dist[op1] == -1){
            dist[op1] = dist[u] + 1;
            q.push(op1);
        }
    }
    cout << dist[n] << endl;
}
