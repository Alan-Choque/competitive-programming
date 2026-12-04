/**
 * Author: Alan Choque / zoryn
 * Task: E. Seek the Truth
 * Date: 4/25/2026 11:10:10 AM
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
        ll maxVal = (1LL << n) - 1;
        cout << 0 << "\n";
        cout.flush();
        cout << "I " << 0 << "\n";
        cout.flush();
        int sz; cin >> sz;
        if(sz == -1) return 0;
        ll c = 0, k = 0;
        if(sz == 1){
            cout << "I " << maxVal << "\n";
            cout.flush();
            int tmp; cin >> tmp;
            if(tmp == -1) return 0;
            ll lo = 1, hi = maxVal;
            while(lo < hi){
                ll mid = (lo + hi + 1) / 2;
                cout << "Q " << mid << "\n";
                cout.flush();
                int cnt; cin >> cnt;
                if(cnt == -1) return 0;
                if(cnt >= 1) lo = mid;
                else hi = mid - 1;
            }
            c = lo;
            k = 1;
        } else {
            ll lo = 1, hi = maxVal;
            while(lo < hi){
                ll mid = (lo + hi + 1) / 2;
                cout << "Q " << mid << "\n";
                cout.flush();
                int cnt; cin >> cnt;
                if(cnt == -1) return 0;
                if(cnt >= 1) lo = mid;
                else hi = mid - 1;
            }
            c = lo;
            if((c & (c - 1)) != 0){
                ll x = c & (-c);
                cout << "I " << x << "\n";
                cout.flush();
                int nSz; cin >> nSz;
                if(nSz == -1) return 0;
                k = (nSz == 2) ? 2 : 3;
            } else {
                cout << "I " << maxVal << "\n";
                cout.flush();
                int tmp; cin >> tmp;
                if(tmp == -1) return 0;
                cout << "Q " << maxVal << "\n";
                cout.flush();
                int cnt; cin >> cnt;
                if(cnt == -1) return 0;
                k = (cnt >= 1) ? 2 : 3;
            }
        }
        cout << "A " << k << " " << c << "\n";
        cout.flush();
    }
    return 0;
}

