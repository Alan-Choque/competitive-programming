/**
 * Author: Alan Choque / zoryn
 * Task: G. The 67th Iteration of "Counting is Fun"
 * Date: 4/4/2026 10:56:19 AM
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

const int MOD = 676767677;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        vi b(n);
        vi cnt(m + 1, 0);
        fore(i, n){
            cin >> b[i];
            cnt[b[i]]++;
        }
        vl S(m + 1, 0);
        for(int i = 1; i <= m; i++){
            S[i] = S[i - 1] + cnt[i - 1];
        }
        ll caminos = 1;
        fore(i , n){
            if(b[i] == 0) continue;
            bool actual = false, previo = false;
            if(i > 0){
                if(b[i - 1] < b[i]) actual = true;
                if(b[i - 1] < b[i] - 1) previo = true;
            }
            if(i < n - 1){
                if(b[i + 1] < b[i]) actual = true;
                if(b[i + 1] < b[i] - 1) previo = true;
            }
            if(!actual){
                caminos = 0;
                break;
            }
            ll ops = 0;
            if(!previo){
                ops = S[b[i]];
            }else{
                ops = S[b[i]] - S[b[i] - 1];
            }
            if(ops <= 0){
                caminos = 0;
                break;
            }
            caminos = (caminos * ops) % MOD;
        }
        cout << caminos << endl;
        
    }
}
