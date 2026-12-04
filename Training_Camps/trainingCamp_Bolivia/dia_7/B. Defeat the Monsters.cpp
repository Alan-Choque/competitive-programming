/**
 * Author: Alan Choque / lounger
 * Task: B. Defeat the Monsters
 * Date: 7/14/2026 2:49:02 PM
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
    const int MAXN = 1000000;
    vi spa(MAXN + 1);
    for(int i = 0; i <= MAXN; i++){
        spa[i] = i;
    }
    for(int i = 2; 1LL *i * i <= MAXN; i++){
        if(spa[i] != i) continue;
        for(int j = i * i; j <= MAXN; j +=i){
            if(spa[j] == j){
                spa[j] = i;
            }
        }
    }
    vi cnt(MAXN + 1, 0);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vi usados;
        fore(i, n){
            int x;
            cin >> x;
            while(x > 1){
                int p = spa[x];
                if(cnt[p] == 0){
                    usados.pb(p);
                }
                cnt[p]++;
                while(x % p == 0){
                    x /= p;
                }
            }
        }
        ll res = 0;
        for(int x : usados){
            res += (cnt[x] + 2) / 3;
            cnt[x] = 0;
        }
        cout << res << endl;
    }
}
