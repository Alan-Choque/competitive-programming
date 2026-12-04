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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        string sx, sy;
        cin >> sx >> sy;
        int n = sx.size();
        int c0 = 0;
        int c1 = 1e9;
        fore(i, n){
            int vx = sx[i] - '0';
            int vy = sy[i] - '0';
            int cy0 = (vy != 0);
            int cy1 = (vy != 1);
            int nc0 = min(c0 + cy0 + (vx != 0), c1 + cy0 + (vx != 1));
            int nc1 = min(c0 + cy1 + (vx != 1), c1 + cy1 + (vx != 0));   
            c0 = nc0;
            c1 = nc1;
        }        
        cout << min(c0, c1) << "\n";
    }
}