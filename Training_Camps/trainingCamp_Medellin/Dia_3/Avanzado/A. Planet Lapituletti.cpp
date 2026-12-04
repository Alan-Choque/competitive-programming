/**
 * Author: Alan Choque / lounger
 * Task: A. Planet Lapituletti
 * Date: 7/2/2026 3:30:01 PM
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

bool valid(int hh, int mm, int h, int m, vi &mir){
    int a = hh / 10;
    int b = hh % 10;
    int c = mm / 10;
    int d = mm % 10;
    if(mir[a] == -1 || mir[b] == -1 || mir[c] == -1 || mir[d] == -1){
        return false;
    }
    int hora_espejo = mir[d] * 10 + mir[c];
    int min_espejo = mir[b] * 10 + mir[a];
    return hora_espejo < h && min_espejo < m;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vi mir(10, -1);
    mir[0] = 0;
    mir[1] = 1;
    mir[2] = 5;
    mir[5] = 2;
    mir[8] = 8;
    int t;
    cin >> t;
    while(t--){
        int h, m;
        cin >> h >> m;
        string s;
        cin >> s;
        int hh = (s[0] - '0') * 10 + (s[1] - '0');
        int mm = (s[3] - '0') * 10 + (s[4] - '0');
        while(!valid(hh, mm, h, m, mir)){
            mm++;
            if(mm == m){
                mm = 0;
                hh++;
            }
            if(hh == h){
                hh = 0;
            }
        }
        cout << setfill('0') << setw(2) << hh << ":";
        cout << setfill('0') << setw(2) << mm << endl;
    }
}
