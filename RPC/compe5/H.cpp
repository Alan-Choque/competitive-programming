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

string fase(int d){
    d %= 28;
    if(d == 0) return "New";
    if(1 <= d && d <= 4) return "Crescent";
    if(5 <= d && d <= 8) return "Quarter";
    if(9 <= d && d <= 13) return "Gibbous";
    if(d == 14) return "Full";
    if(15 <= d && d <= 19) return "Gibbous";
    if(20 <= d && d <= 22) return "Quarter";
    return "Crescent";
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vector<string> a(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    for(int k = 1; k <= 28; k++){
        bool ok = true;
        for (int i = 1; i <= n; i++) {
            if(fase(i * k) != a[i]) ok = false;
        }
        if(ok){
            cout << k << endl;
            return 0;
        }
    }
}

