/**
 * Author: Alan Choque / lounger
 * Task: H. Hours in Class
 * Date: 7/8/2026 3:33:18 PM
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

const int LIM = 17;

vii factor(int x){
    vii f;
    for(int i = 2; i * i <= x; i++){
        if(x % i == 0){
            int c = 0;
            while(x % i == 0){
                x /= i;
                c++;
            }
            f.pb({i, c});
        }
    }
    if(x > 1){
        f.pb({x, 1});
    }
    return f;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);  
    int q;
    cin >> q;
    map<int, int> cnt;
    set<int> activos;
    while(q--){
        int op, t;
        cin >> op >> t;
        if(op == 1){
            vii f = factor(t);
            for(auto [p, v] : f){
                cnt[p] = min(LIM, cnt[p] + v);
                if(cnt[p] < LIM){
                    activos.insert(p);
                }else{
                    activos.erase(p);
                }
            }
        }else if(op == 2){
            for(auto it = activos.begin(); it != activos.end();){
                int p = *it;
                cnt[p] = min(LIM, cnt[p] * t);
                if(cnt[p] == LIM){
                    it = activos.erase(it);
                }else{
                    it++;
                }
            }
        }else{
            vii f = factor(t);
            bool ok = true;
            for(auto [p, n] : f){
                if (cnt[p] < n) {
                    ok = false;
                }
            }
            if(ok) cout << "Yes\n";
            else cout << "No\n";
        }
    }
}
