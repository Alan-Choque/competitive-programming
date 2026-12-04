/**
 * Author: Alan Choque / lounger
 * Task: M. Mysterious Code
 * Date: 7/24/2026 5:11:51 PM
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

vi prefix(string s){
    vi pi(SIZE(s));
    for(int i = 1; i < SIZE(s); i++){
        int j = pi[i - 1];
        while(j && s[i] != s[j])
            j = pi[j - 1];
        if(s[i] == s[j])
            j++;
        pi[i] = j;
    }
    return pi;
}

int nxt(string &s, vi &pi, int j, char c){
    while(j && s[j] != c)
        j = pi[j - 1];
    if(s[j] == c)
        j++;
    return j;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string c, s, t;
    cin >> c >> s >> t;
    vi ps = prefix(s);
    vi pt = prefix(t);
    int ns = SIZE(s);
    int nt = SIZE(t);
    int inf = -1e9;
    vvi dp(ns, vi(nt, inf));
    dp[0][0] = 0;
    for(char x : c){
        vvi ndp(ns, vi(nt, inf));
        for(int i = 0; i < ns; i++){
            for(int j = 0; j < nt; j++){
                if(dp[i][j] == inf)
                    continue;
                for(char letra = 'a'; letra <= 'z'; letra++){
                    if(x != '*' && x != letra)
                        continue;
                    int a = nxt(s, ps, i, letra);
                    int b = nxt(t, pt, j, letra);
                    int val = dp[i][j];
                    if(a == ns){
                        val++;
                        a = ps[ns - 1];
                    }
                    if(b == nt){
                        val--;
                        b = pt[nt - 1];
                    }
                    ndp[a][b] = max(ndp[a][b], val);
                }
            }
        }
        dp = ndp;
    }
    int res = inf;
    for(vi fila : dp)
        for(int x : fila)
            res = max(res, x);
    cout << res << '\n';
    return 0;
}
