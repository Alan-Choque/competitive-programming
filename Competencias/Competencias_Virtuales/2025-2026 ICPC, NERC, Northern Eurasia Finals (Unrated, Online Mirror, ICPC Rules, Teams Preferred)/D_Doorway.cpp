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
    int n;
    cin >> n;
    ll limI = 0;
    ll limD = 2e9;
    ll minH = 2e9; 
    vector<pair<ll, ll>> bloq;
    fore(i, n){
        int k;
        ll x1, x2;
        cin >> k >> x1 >> x2;
        limI = max(limI, x1);
        limD = min(limD, x2);
        vector<ll> l(k);
        ll sumL = 0;
        fore(j, k){
            cin >> l[j];
            sumL += l[j];
        }
        ll holg = (x2 - x1) - sumL;
        minH = min(minH, holg);
        ll act = x1;
        fore(j, k){
            if(l[j] > holg){
                bloq.pb({act + holg, act + l[j]});
            }
            act += l[j];
        }
    }
    if(limI >= limD || minH < 0){
        cout << 0 << "\n";
        return 0;
    }
    sort(all(bloq));
    ll res = 0;
    ll ult = limI;
    for(auto p : bloq){
        ll ini = max(p.first, limI);
        ll fin = min(p.second, limD);
        if(ini >= limD) break;
        if(fin <= limI) continue;
        if(ini > ult){
            res = max(res, ini - ult);
        }
        ult = max(ult, fin);
    }
    if(limD > ult){
        res = max(res, limD - ult);
    }
    cout << min(res, minH) << "\n";
    return 0;
}