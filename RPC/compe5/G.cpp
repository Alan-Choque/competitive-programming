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

int backi(int i, int m, vi& ecuipos){
    if(i == SIZE(ecuipos)){
        return 0;
    }
    int maxi = backi(i + 1, m, ecuipos);
    if((m & ecuipos[i]) == 0){
        maxi = max(maxi, 1 + backi(i + 1, m | ecuipos[i], ecuipos));
    }
    return maxi;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int l, n;
    cin >> l >> n;
    vi a;
    fore(i, n){
        string s;
        cin >> s;
        int ecui = 0;
        bool is_valid = true;
        for (char c : s) {
            int bit = c - 'A';
            if (bit < 0 || bit >= l) {
                is_valid = false;
                break;
            }
            if ((ecui & (1 << bit)) != 0) {
                is_valid = false;
                break;
            }
            ecui |= (1 << bit);
        }
        if (is_valid) {
            a.push_back(ecui);
        }
    }
    cout << backi(0, 0, a) << "\n";
}

