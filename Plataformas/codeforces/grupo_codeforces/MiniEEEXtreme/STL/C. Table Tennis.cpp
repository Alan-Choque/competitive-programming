/**
 * Author: Alan Choque / lounger
 * Task: C. Table Tennis
 * Date: 7/22/2026 9:14:30 AM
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
    ll n, k;
    cin >> n >> k;
    deque<pair<int, int>> a;
    int maximo = 0;
    fore(i, n){
        int x;
        cin >> x;
        a.pb({x, 0});
        maximo = max(maximo, x);
    }
    if(k >= n){
        cout << maximo << endl;
        return 0;
    }
    int target = a.front().ss;
    while(target < k){
        int a1 = a.front().ff;
        int target1 = a.front().ss;
        a.pop_front();
        int b = a.front().ff;
        int target2 = a.front().ss;
        a.pop_front();
        if(a1 > b){
            a.push_back({b, 0});
            target1++;
            target = target1;
            a.push_front({a1, target1});
        }else{
            a.push_back({a1, 0});
            target2++;
            target = target2;
            a.push_front({b, target2});
            
        }
    }
    cout << a.front().ff << endl;
}
