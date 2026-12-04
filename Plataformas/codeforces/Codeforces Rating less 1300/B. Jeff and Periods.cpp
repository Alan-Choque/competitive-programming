/**
 * Author: Alan Choque / lounger
 * Task: B. Jeff and Periods
 * Date: 3/24/2026 7:35:10 PM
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
    int n;
    cin >> n;
    vvi a(100001);
    vii b;
    for(int i = 1; i <= n; i++){
        int x;
        cin >> x;
        a[x].pb(i);
    }
    for(int i = 1; i <= 100000; i++){
        bool ok = true;
        if(a[i].empty()) continue;
        if(SIZE(a[i]) == 1) {b.pb({i, 0}); continue;}
        int d = a[i][1] - a[i][0];
        for(int j = 2; j < SIZE(a[i]); j++){
            if(a[i][j] - a[i][j - 1] != d){
                ok = false;
                break;
            }
        }
        if(ok){
            b.pb({i, d});
        }
    }
    //sort(all(b));
    cout << SIZE(b) << endl;
    for(auto c : b){
        cout << c.ff << " " << c.ss << endl;
    }
    return 0;
}
