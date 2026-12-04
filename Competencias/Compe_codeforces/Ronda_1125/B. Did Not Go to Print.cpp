/**
 *
 * Author: Alan Choque / lounger
 * Task: B. Did Not Go to Print
 * Date: 10/7/2026 10:53:33 AM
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
        int n;
        cin >> n;
        string s;
        cin >> s;
        stack<int> p;
        vector<bool> ok(n + 1, false);
        fore(i, n){
            int d = i + 1;
            if(s[i] == '1'){
                p.push(d);
            }else if(s[i] == '2'){
                if(!p.empty()){
                    ok[p.top()] = true;
                    p.pop();
                }else{
                    ok[d] = true;
                }
            }else{
                ok[d] = true;
            }
        }
        vi res;
        for(int i = 1; i <=n ;i++){
            if(!ok[i]){
                res.pb(i);
            }
        }
        cout << SIZE(res) << endl;
        out(res);
        cout << endl;
    }
}
