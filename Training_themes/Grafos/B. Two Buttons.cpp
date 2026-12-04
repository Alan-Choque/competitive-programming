/**
 * Author: Alan Choque / lounger
 * Task: B. Two Buttons
 * Date: 9/15/2026 10:23:05 PM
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
    queue<int> q;
    q.push(n);
    vi dist(2*max(n, m) + 5, -1);
    dist[n] = 0;
    int tam = 2 * max(n, m) + 5;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        if(u == m) break;
        int op1 = u * 2;
        int op2 = u - 1;
        if(op1 < tam && dist[op1] == -1){
            dist[op1] = dist[u] + 1;
            q.push(op1);
        }
        if(op2 >= 1 && dist[op2] == -1){
            dist[op2] = dist[u] + 1;
            q.push(op2);
        }
    }
    cout << dist[m ] << endl;
}
