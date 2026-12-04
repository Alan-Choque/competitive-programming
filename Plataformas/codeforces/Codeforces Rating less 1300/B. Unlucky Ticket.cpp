/**
 * Author: Alan Choque / lounger
 * Task: B. Unlucky Ticket
 * Date: 3/31/2026 7:58:44 AM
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
    string s;
    cin >> s;
    int j = 2*n - 1;
    vi a(n), b(n);
    fore(i, n) a[i] = s[i] - '0';
    fore(i, n) b[i] = s[i + n] - '0';
    sort(all(a));
    sort(all(b));
    bool r1 = true, r2 = true;
    fore(i, n){
        r1 &= (a[i] > b[i]);
        r2 &= (a[i] < b[i]);
    }
    cout << (r1 || r2 ? "YES\n" : "NO\n") << endl;
    return 0;
}
