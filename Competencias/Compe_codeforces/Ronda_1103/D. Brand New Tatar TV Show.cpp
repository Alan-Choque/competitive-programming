/**
 * Author: Alan Choque / lounger
 * Task: D. Brand New Tatar TV Show
 * Date: 6/12/2026 11:49:57 AM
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
        int n, k;
        cin >> n >> k;
        vi cnt(n + 2, 0);
        vi pierde(n + 2, 0);
        fore(i, n){
            int x;
            cin >> x;
            cnt[x]++;
        }
        int malos = 0;
        bool res = false;
        for(int v = n; v >= 1; v--){
            if(v + 1 <= n && cnt[v + 1] > 0 && pierde[v + 1]){
                malos++;
            }
            if(v + k + 1 <= n && cnt[v + k + 1] > 0 && pierde[v + k + 1]){
                malos--;
            }
            if(cnt[v] == 0){
                continue;
            }
            bool gana = false;
            if(cnt[v] % 2 == 0){
                gana = true;
            }
            if(malos > 0){
                gana = true;
            }
            if(gana){
                res = true;
            }else{
                pierde[v] = 1;
            }
        }
        if(res){
            cout << "YES\n";
        }else{
            cout << "NO\n";
        }
    }
}
