/**
 * Author: Alan Choque / lounger
 * Task: B. Hungry Sequence
 * Date: 3/29/2026 4:23:49 PM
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

void criba(int n){
    if(n < 1) return;
    int limite = (n < 6) ? 15 : n * (log(n) + log(log(n)));
    vector<bool> primo(limite + 1, true);
    primo[0] = primo[1] = false;
    int encon = 0;
    for(int i = 2; i * i <= limite; i++){
        if(primo[i]){
            for(int p = i * i; p <= limite; p += i){
                primo[p] = false;
            }
        }
    }
    for(int i = 2; encon < n; i++){
        if(primo[i]){
            cout << i << " ";
            encon++;
        }
    }
    cout << endl;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    criba(n);
    return 0;
}
