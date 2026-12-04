/**
 * Author: Alan Choque / lounger
 * Task: B. Appleman and Card Game
 * Date: 6/5/2026 1:09:52 PM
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
    ll n, k;
    cin >> n >> k;
    string s;
    vl v(128, 0);
    fore(i, n){
        char c;
        cin >> c;
        v[c]++;
    }
    sort(rall(v));
    ll  i = 0;
    ll res = 0;
    while(k > 0){
        if(k >= v[i]){
            res += v[i]*v[i];
            k -= v[i];
        }else{
            //int x = v[i] - k;
            res += k * k;
            //k -= x;
            k = 0;
        }
        i++;
    }
    cout << res << endl;
}
