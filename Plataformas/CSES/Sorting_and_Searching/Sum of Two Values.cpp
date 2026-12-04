/**
 * Author: Alan Choque / lounger
 * Task: Sum of Two Values
 * Date: 6/8/2026 3:30:02 PM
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
    int n, x;
    cin >> n >> x;
    vll a(n);
    fore(i, n){
        int x;
        cin >> x;
        a[i] = {x, i};
    }
    ll i = 0, j = n - 1;
    sort(all(a));
    while(i < j){
        if(a[i].ff + a[j].ff < x){
            i++;
        }else if(a[i].ff + a[j].ff > x){
            j--;
        }else if(a[i].ff + a[j].ff == x){
            cout << ++a[i].ss << " " << ++a[j].ss << endl;
            return 0;
        }
    }
    cout << "IMPOSSIBLE"<< endl;
}
