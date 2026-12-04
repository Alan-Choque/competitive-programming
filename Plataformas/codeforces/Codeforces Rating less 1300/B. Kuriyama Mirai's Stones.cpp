/**
 * Author: Alan Choque / lounger
 * Task: B. Kuriyama Mirai's Stones
 * Date: 6/3/2026 3:34:24 PM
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

ll n;
vl a, pref, pref2, c;

void build(){
    pref[0] = a[0];
    for(int i = 1; i < n; i++){
        pref[i] = pref[i - 1] + a[i];
    }
}

void build_ord(){
    pref2[0] = c[0];
    for(int i = 1; i < n; i++){
        pref2[i] = pref2[i - 1] + c[i];
    }
}

ll query(int b, int e){
    if(b == 0) return pref[e];
    return pref[e] - pref[b - 1];
}

ll query2(int b, int e){
    if(b == 0) return pref2[e];
    return pref2[e] - pref2[b - 1];
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    a.resize(n); pref.resize(n); pref2.resize(n);
    in(a);
    int q;
    cin >> q;
    c = a;
    sort(all(c));
    build();
    build_ord();
    while(q--){
        int x;
        cin >> x;
        if(x == 1){
            ll l, r;
            cin >> l >> r;
            cout << query(--l, --r) << endl;
        }else{
            ll l, r;
            cin >> l >> r;
            cout << query2(--l, --r) << endl;
        }
    }
}
