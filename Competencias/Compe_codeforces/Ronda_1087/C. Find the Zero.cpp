/**
 * Author: Alan Choque / zoryn
 * Task: C. Find the Zero
 * Date: 3/21/2026 11:56:08 AM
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

int pregunta(int i, int j){
    cout << "? " << i << " " << j << endl;
    int r;
    cin >> r;
    if(r == -1) exit(0);
    return r;
}

void res(int k){
    cout << "! " << k << endl;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        if(pregunta(1, 2) == 1){
            res(1);
            continue;
        }
        if(pregunta(2, 3) == 1){
            res(2);
            continue;
        }
        if(pregunta(1, 3) == 1){
            res(1);
            continue;
        }
        bool listo = false;
        for(int i = 4; i + 1 <= 2 * n; i += 2){
            if(pregunta(i, i + 1) == 1){
                res(i);
                listo = true;
                break;
            }
        }
        if(listo) continue;
        res(2 * n);
    }
    return 0;
}
