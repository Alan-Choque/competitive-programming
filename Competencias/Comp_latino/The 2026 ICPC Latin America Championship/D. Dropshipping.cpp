/**
 * Author: Alan Choque / zoryn
 * Task: D. Dropshipping
 * Date: 3/7/2026 1:38:20 PM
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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define SIZE(v) (int)v.size();

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, X, K;
    cin >> N >> X >> K;
    vl A(N + 1);
    for(int i = 1; i <= N; i++){
        cin >> A[i];
    }
    multiset<pll> st;
    int primero = max(1, N - K);
    for(int i = primero; i <= N; i++){
        st.insert({A[i], i});
    }
    ll res = 0;
    for(int t = N; t >= 1; t--){
        bool desc = (t % (X + 1) == 0);
        if(desc){
            auto it = prev(st.end());
            res += it->first / 2;
            st.erase(it);
        }else{
            auto it = st.begin();
            st.erase(it);
        }
        int ni = t - K - 1;
        if(ni >= 1) st.insert({A[ni], ni});
    }
    cout << res << endl;
    return 0;
}
