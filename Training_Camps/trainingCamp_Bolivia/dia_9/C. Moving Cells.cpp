/**
 * Author: Alan Choque / lounger
 * Task: C. Moving Cells
 * Date: 7/16/2026 4:50:00 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <deque>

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

const ll INF = 4e18;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >>n >> m;
    vl s(m), t(m), tam(m);
    fore(i, m){
        cin >> s[i] >> t[i];
        tam[i] = t[i] - s[i]  + 1;
    }
    int inicio = n - tam[0] + 1;
    vl dp(n + 1, INF);
    for(int i = 1; i <= inicio; i++){
        dp[i] = abs(s[0] - i);
    }
    for(int i = 1; i < m; i++){
        int prevTam = tam[i - 1];
        int actualtam = tam[i];
        int prevmaxi = n - prevTam + 1;
        int actualmaxi = n - actualtam + 1;
        vl ndp(n + 1, INF);
        deque<int> q;
        int r = 0;
        for(int j = 1; j <= actualmaxi; j++){
            int l = max(1, j - prevTam + 1);
            int nr = min(prevmaxi, j + actualtam - 1);
            while(r < nr){
                r++;
                while(!q.empty() && dp[q.back()] >= dp[r]){
                    q.pop_back();
                }
                q.push_back(r);
            }
            while(!q.empty() && q.front() < l){
                q.pop_front();
            }
            ndp[j] = dp[q.front()] + abs(s[i] - j);

        }
        dp.swap(ndp);
    }
    ll res = INF;
    int ulmax = n - tam[m - 1] + 1;
    for(int i = 1; i <= ulmax; i++){
        res = min(res, dp[i]);
    }
    cout << res << endl;
}
