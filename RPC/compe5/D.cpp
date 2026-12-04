/**
 * Author: Alan Choque / lounger
 * Task: A Stack of Gold
 * Date: 06/13/2026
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
    int n, x, y, d;
    cin >> n >> x >> y >> d;
    vvl dp(n + 1, vl(n + 1));
    dp[x][y] = 1;
    ll juntos = 0;
    auto mov = [&](int a){
        vi r;
        if(a == 1) r = {1, 2};
        else if(a == n) r = {n - 1, n};
        else r = {a - 1, a + 1};
        return r;
    };
    for(int dia = 1; dia <= d; dia++){
        juntos *= 4;
        vvl ndp(n + 1, vl(n + 1));
        for(int a = 1; a <= n; a++){
            for(int b = 1; b <= n; b++){
                if(dp[a][b] == 0) continue;
                vi ma = mov(a), mb = mov(b);
                for(int na : ma){
                    for(int nb : mb){
                        if(na == nb) juntos += dp[a][b];
                        else ndp[na][nb] += dp[a][b];
                    }
                }
            }
        }
        dp = ndp;
    }
    ll den = 1LL << (2 * d);
    ll g = gcd(juntos, den);
    cout << juntos / g << '/' << den / g << '\n';
    return 0;
}

