/**
 * Author: Alan Choque / lounger
 * Task: B. Nauuo and Cards
 * Date: 7/22/2026 3:02:52 PM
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
    cin >> n;
    vi a(n + 1), b(n + 1), pos(n + 1);
    for(int i = 1; i <=n ;i++){
        cin >> a[i];
        if (a[i] != 0) {
            pos[a[i]] = 0;
        }
    }
    for(int i = 1; i <= n; i++){
        cin >> b[i];
        if(b[i] != 0){
            pos[b[i]] = i;
        }
    }
    if(pos[1] != 0){
        int sig = 2;
        while(sig <= n && pos[sig] == pos[1] + sig - 1){
            sig++;
        }
        if(pos[sig - 1] == n){
            int x = sig;
            while(x <= n && pos[x] <= x - sig){
                x++;
            }
            if(x > n){
                cout << n - sig + 1 << endl;
                return 0;
            }
        }
    }
    int res = 0;
    for(int i = 1; i <=n ;i++){
        res = max(res, pos[i] -i + 1 + n);
    }
    cout << res << endl;
}
