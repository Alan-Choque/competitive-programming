/**
 * Author: Alan Choque / lounger
 * Task: D. Goods on the Shelf
 * Date: 6/9/2026 11:34:12 AM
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


bool estaBien(vi &a, vi &vis, int &mar){
    mar++;
    int ult = -1;
    fore(i, SIZE(a)){
        if(i == 0 || a[i] != ult){
            if(vis[a[i]] == mar){
                return false;
            }
            vis[a[i]] = mar;
            ult = a[i];
        }
    }
    return true;
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl a(n);
        in(a);
        vl ord = a;
        sort(all(ord));
        ord.erase(unique(all(ord)), ord.end());
        vi b(n);
        fore(i, n){
            b[i] = lower_bound(all(ord), a[i]) - ord.begin();
        }
        int m = SIZE(ord);
        vi vis(m + 1, 0);
        int mar = 0;
        if(estaBien(b, vis, mar)){
            cout << "YES\n";
            continue;
        }
        vi ini, fin, val;
        vi cnt(m + 1, 0);
        int i = 0;
        while(i < n){
            int j = i;
            while(j < n && b[j] == b[i]){
                j++;
            }
            ini.pb(i);
            fin.pb(j - 1);
            val.pb(b[i]);
            cnt[b[i]]++;
            i = j;
        }
        int extra = 0;
        fore(i, m){
            if(cnt[i] > 1){
                extra += cnt[i] - 1;
            }
        }
        if(extra > 4){
            cout << "NO\n";
            continue;
        }
        vi pos;
        fore(i, SIZE(ini)){
            if(cnt[val[i]] > 1){
                for(int d = -1; d <= 1; d++){
                    int x = ini[i] + d;
                    int y = fin[i] + d;
                    if(x >= 0 && x < n){
                        pos.pb(x);
                    }
                    if(y >= 0 && y < n){
                        pos.pb(y);
                    }
                }
            }
        }
        sort(all(pos));
        pos.erase(unique(all(pos)), pos.end());
        bool ok = false;
        fore(i, SIZE(pos)){
            for(int j = i + 1; j < SIZE(pos); j++){
                swap(b[pos[i]], b[pos[j]]);
                if(estaBien(b, vis, mar)){
                    ok = true;
                }
                swap(b[pos[i]], b[pos[j]]);
            }
        }
        if(ok){
            cout << "YES\n";
        }else{
            cout << "NO\n";
        }
    }
}
