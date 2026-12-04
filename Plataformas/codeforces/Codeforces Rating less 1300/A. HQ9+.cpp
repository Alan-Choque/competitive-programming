/**
 * Author: Alan Choque / lounger
 * Task: A. HQ9+
 * Date: 3/8/2026 6:27:58 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <mutex>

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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m, s1, s2;
    cin >> n;
    vl a(100021), b(100021), pos(100021);
    fore(i , n){
        cin >> a[i];
        pos[a[i]] = i;
    }
    cin >> m;
    fore(i, m){
        cin >> b[i];
    }
    s1 =0, s2 = 0;
    fore(i , m){
        s1+= pos[b[i]] + 1;
        s2 += n - pos[b[i]];
    }
    cout << s1 <<" "<<s2 << endl;
    return 0;
}
