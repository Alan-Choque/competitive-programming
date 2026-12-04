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
    int n;
    cin >> n;
    map<ll, ll> frec;
    for(int i = 0; i < 10 * n; i++){
        int a, b, c, d, e;
        cin >> a >> b >> c >> d >> e;
        frec[a]++;
        frec[b]++;
        frec[c]++;
        frec[d]++;
        frec[e]++;
    }
    vi res;
    for(auto [x, y] : frec){
        if(y > 2 * n){
            res.pb(x);
        }
    }
    if(res.empty()){
        cout << -1 << endl;
    }else{
        for(int i = 0; i < SIZE(res); i++){
            cout << res[i];
            if(i < SIZE(res) - 1){
                cout << " ";
            }
        }
        cout << endl;
    }
}
