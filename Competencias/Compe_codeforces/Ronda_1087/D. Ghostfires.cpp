/**
 * Author: Alan Choque / zoryn
 * Task: D. Ghostfires
 * Date: 3/21/2026 11:19:00 AM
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

void poner(string &s, char a, char b, int cnt){
    while(cnt--){
        s += a;
        s += b;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        int r, g, b;
        cin >> r >> g >> b;
        vector<pair<int,char>> v = {{r, 'R'},{g, 'G'},{b, 'B'}};
        sort(rall(v));
        int x = v[0].first;
        int y = v[1].first;
        int z = v[2].first;
        char A = v[0].second;
        char B = v[1].second;
        char C = v[2].second;
        x = min(x, y + z + 1);
        string s;
        int d = y + z - x;
        if(d == -1){
            poner(s, A, C, z);
            poner(s, A, B, y);
            s += A;
        }
        else if(d <= 1){
            poner(s, C, A, z);
            poner(s, B, A, y - d);
            if(d == 1) s += B;
        }
        else{
            if(d & 1){
                z--;
                s += C;
                d--;
            }
            int ab = (x + y - z) / 2;
            int cb = (y + z - x) / 2;
            int ca = (x + z - y) / 2;
            string pref;
            poner(pref, A, B, ab);
            poner(pref, C, B, cb);
            poner(pref, C, A, ca);
            s = pref + s;
        }
        cout << s << '\n';
    }
    return 0;
}
