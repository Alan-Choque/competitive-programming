/**
 * Author: Alan Choque / lounger
 * Task: H. Soldier and Cards
 * Date: 7/23/2026 9:33:16 AM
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
    queue<int> st1, st2;
    int k1;
    cin >> k1;
    fore(i, k1){
        int x;
        cin >> x;
        st1.push(x);
    }
    int k2;
    cin >> k2;
    fore(i, k2){
        int x;
        cin >> x;
        st2.push(x);
    }
    int limite = 10600;
    ll res = 0;
    while(!st1.empty() && !st2.empty()){
        if(res > limite){
            cout << -1 << endl;
            return 0;
        }
        ll a = st1.front(); st1.pop();
        ll b = st2.front(); st2.pop();
        res++;
        if(a > b){
            st1.push(b);
            st1.push(a);
        }else{
            st2.push(a);
            st2.push(b);
        }
    }
    if(st1.empty()){
        cout << res << ' ' << 2 << endl;
    }else{
        cout << res << " " << 1 << endl;
    }
}
