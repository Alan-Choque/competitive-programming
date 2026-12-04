/*
 * Author: Alan Choque / zoryn
 * Task: J. Jaime's Palace
 * Date: 3/7/2026 11:08:48 AM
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
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int P, D;
    cin >> P >> D;
    vi K(D);
    in(K);
    vi a(P, 0), cnt(D+1,0);
    int kAct = K[0];
    fore(dia, D){
        int k = K[dia];
        fore(i, k) a[i]++;
        fill(all(cnt),0);
        fore(i, k) cnt[a[i]]++;
        int pos = 0;
        for(int u = 0; u <= D; u++){
            while(cnt[u]--) a[pos++] = u;
        }
    }
    int res = 0;
    for(int x : a) res = max(res, x);
    cout << res << endl;
    //}
}
