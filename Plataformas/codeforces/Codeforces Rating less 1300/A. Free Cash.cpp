/**
 * Author: Alan Choque / lounger
 * Task: A. Free Cash
 * Date: 6/4/2026 5:28:11 PM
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
    vii a(n);
    fore(i, n){
        cin >> a[i].ff >> a[i].ss;
    }
    int res = 1, best = 0;
    bool ok = false;
    for(int i = 0; i < n - 1; i++){
        if(a[i].ff == a[i + 1].ff){
            if(a[i].ss == a[i + 1].ss){
                res++;
                ok = true;
            }else{
                best = max(res, best);
                res = 1;
            }
        }else{
            best = max(res, best);
            res = 1;
        }
    }
    if(!ok) cout << 1 << endl;
    else cout << max(best, res) << endl;
}
