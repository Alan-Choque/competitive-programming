/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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
    int n, m, t;
    cin >> n >> m >> t;
    while(m--) {
        ll p, s, l;
        char d;
        cin >> p >> s >> d >> l;
        if(d == 'R') p += s * t;
        else p -= s * t;
        ll r = p + l - 1;
        string ans(n, '=');
        for(int i = 0; i < n; i++) {
            if(i >= p && i <= r) {
                ans[i] = '#';
                if(d == 'R' && i == r) ans[i] = '!';
                if(d == 'L' && i == p) ans[i] = '!';
            }
        }
        cout << ans << '\n';
    }
}
