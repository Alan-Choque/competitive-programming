/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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
    int n, m;
    cin >> n >> m;
    vector<map<int, int>> v(n+1);
    fore(i, m){
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        v[x1][y1] = x2;
        v[x2][y2] = x1;
    }
    for(int i = 1; i <= n; i++){
        int x = i, y = 0;
        while(true){
            auto it = v[x].upper_bound(y);
            if(it == v[x].end()) break;
            y = it->ff;
            x = it->ss;
        }
        cout <<x << '\n';
    }
}
