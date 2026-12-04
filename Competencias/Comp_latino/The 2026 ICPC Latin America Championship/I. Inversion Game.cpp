/**
 * Author: Alan Choque / zoryn
 * Task: I. Inversion Game
 * Date: 3/7/2026 2:40:03 PM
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
    int n;
    cin >> n;
    vi cnt(n + 1, 0);
    fore(i , n){
        int x;
        cin >> x;
        cnt[x]++;
    }
    int imp = 0;
    for(int i = 1; i<= n; i++){
        if(cnt[i] & 1) imp++;
    }
    if(imp <= 1){
        cout << "E\n";
    }else if(imp % 2 == 0){
        cout << "F\n";
    }else{
        cout << "S\n";
    }
    return 0;
}
