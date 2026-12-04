/**
 * Author: Alan Choque / lounger
 * Task: J. Jongmah
 * Date: 7/22/2026 3:24:53 PM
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

const int INF = -1e9;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vi cnt(m + 1);
    fore(i, n){
        int x;
        cin >> x;
        cnt[x]++;
    }
    vvi dp(3, vi(3));
    vvi nuevo(3, vi(3));
    fore(i, 3){
        fore(j, 3){
            dp[i][j] = INF;
        }
    }
    dp[0][0] = 0;
    for(int valor = 1; valor <= m; valor++){
        fore(i, 3){
            fore(j, 3){
                nuevo[i][j] = INF;
            }
        }
        for(int i = 0; i <= 2; i++){
            for(int j = 0; j <= 2; j++){
                if(dp[i][j] == INF){
                    continue;
                }
                for(int k = 0; k <= 2; k++){
                    int usados = k + i + j;
                    if (usados > cnt[valor]) {
                        continue;
                    }
                    int tripleSeguidos = (cnt[valor] - usados) / 3;
                    int tripleConsecutivos = i;
                    nuevo[j][k] = max(nuevo[j][k], dp[i][j] + tripleSeguidos + tripleConsecutivos);
                }
            }
        }
        fore(i, 3){
            fore(j, 3){
                dp[i][j] = nuevo[i][j];
            }
        }
    }
    cout << dp[0][0] << endl;
}
