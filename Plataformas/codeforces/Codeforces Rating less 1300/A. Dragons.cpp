/**
 * Author: Alan Choque / lounger
 * Task: A. Dragons
 * Date: 3/13/2026 10:29:43 PM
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
#define SIZE(v) (int)v.size();

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int s, n;
    cin >> s >> n;
    vii a(n);
    fore(i, n){
        cin >> a[i].ff >> a[i].ss;
    }
    int costo = 0, fuerza = 0;
    sort(all(a));
    bool flag = true;
    fore(i, n){
        if(s > a[i].ff){
            s += a[i].ss;
        }else{
            flag = false;
            break;
        }
    }
    cout << (flag ? "YES\n" : "NO\n");
    return 0;

}
