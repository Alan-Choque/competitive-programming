/**
 * Author: Alan Choque / lounger
 * Task: C. Fox And Names
 * Date: 9/7/2026 3:41:06 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cstdio>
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
#define out(v) for(auto &i : v) cout << i;
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vvi g(26);
    int n;
    cin >> n;
    vector<string> a(n);
    vi indegree(26, 0);
    in(a);
    fore(i, n - 1){
        string s = a[i];
        string t = a[i + 1];
        int idx = -1;
        fore(j, min(SIZE(t), SIZE(s))){
            if(s[j] != t[j]){
                idx = j;
                break;
            }
        }
        if(idx != -1){
            g[s[idx] - 'a'].pb(t[idx] - 'a');
            indegree[t[idx] - 'a']++;
        }else{
            if(SIZE(s) > SIZE(t)){
                cout << "Impossible\n";
                return 0;
            }
        }
    }
    priority_queue<int, vi, greater<int>> pq;
    fore(i, 26){
        if(indegree[i] == 0){
            pq.push(i);
        }
    }
    vector<char> orden;
    int procesados = 0;
    while(!pq.empty()){
        int u = pq.top();
        pq.pop();
        procesados++;
        orden.pb('a' + u);
        for(int v : g[u]){
            indegree[v]--;
            if(indegree[v] == 0){
                pq.push(v);
            }
        }
    }
    if(procesados == 26){
        out(orden);
    }else{
        cout << "Impossible\n";
    }
}
