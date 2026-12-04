/**
 * Author: Alan Choque / lounger
 * Task: C. Books on a Shelf
 * Date: 11/12/2026 12:04:25 PM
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
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vi a(n), l, d, m;
        in(a);
        sort(all(a));
        fore(i, n){
            int j = i;
            while(j < n && a[i] == a[j]) j++;
            l.pb(a[i]);
            if(j - i >= 2) d.pb(a[i]);
            for(int k = i + 2; k < j; k++){
                m.pb(a[i]);
            }
            i = j - 1;
        }
        cout << SIZE(l) + SIZE(d) << '\n';
        out(l);
        out(m);
        reverse(all(d));
        out(d);
        cout << endl;
    }
}
