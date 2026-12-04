/*
 * Author: Alan Choque / lounger
 * Task: F. Jesse and Cookies
 * Date: 7/22/2026 9:43:38 PM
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
/*
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k;
    cin >> n >> k;
    priority_queue<ll, vl, greater<ll>> s;
    ll galletas = 0;
    fore(i, n){
        ll x;
        cin >> x;
        s.push(x);
    }
    ll res = 0;
    while(SIZE(s) > 1 && s.top() < k){
        ll a = s.top(); s.pop();
        ll b = s.top(); s.pop();
        ll nuevaGalleta = a +(b * 2);
        s.push(nuevaGalleta);
        res++;
    }
    if(s.top() < k || s.empty()){
        cout << - 1 << endl;
    }else{
        cout << res << endl;
    }
}
*/

int main() {
    int n; ll k; cin >> n >> k;
    vector<ll> a(n); for(auto &x: a) cin >> x;
    sort(a.begin(), a.end());
    ll res = a[0];
    ll maximo = a[1];
    for(int i = 0; i < n - 1; ++i) {
        if(res >= k) {
            cout << "YES";
            return 0;
        }
        cout << "maximo :" << maximo << endl;
        cout << "i " << i << endl;
        res += 2 * maximo;
        maximo = max({maximo, a[i + 1], a[i]});
    }
    cout << "NO" << '\n';
}

