/**
 * Author: Alan Choque / lounger
 * Task: G. Cards
 * Date: 7/29/2026 12:53:52 PM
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
    int n;
    string s;
    cin >> n >> s;
    int cnt[3] = {};
    string colores = "BGR";
    for(char c : s){
        if(c == 'B') cnt[0]++;
        if(c == 'G') cnt[01]++;
        if(c == 'R') cnt[2]++;
    }
    int diferentes = 0;
    fore(i, 3){
        diferentes += cnt[i] > 0;
    }
    string res;
    fore(i, 3){
        bool ok = false;
        if(cnt[i] == 0){
            int x = (i + 1) % 3;
            int y = (i + 2) % 3;
            if(cnt[x] > 0 && cnt[y] > 0){
                ok = true;
            }
        }else{
            if(diferentes == 1 || diferentes == 3){
                ok = true;
            }else{
                fore(j, 3){
                    if(i != j && cnt[j] > 1){
                        ok = true;
                    }
                }
            }
        }
        if(ok) res += colores[i];
    }
    cout << res << endl;
}
