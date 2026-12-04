/**
 * Author: Alan Choque / zoryn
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
    int t;
    cin >> t;
    vi fr(205, 0);
    int maxi = 0;
    fore(i, t){
        int d;
        cin >> d;
        fr[d]++;
        maxi = max(maxi, d);
    }
    for(int n = 1; n <= 205; n++){
        if(2 * n  - 2 < maxi) continue;
        bool flag = true;
        for(int i  = 0; i <= maxi; i++){
            int valor = 0;
            if(i < n){
                valor += i;
            }
            if(i <= 2 * n - 2) valor += 2 * n - 1 - i;
            if(fr[i] > valor){
                flag = false;
                break;
            }
        }
        if(flag){
            cout << n << endl;
            return 0;
        }
    }
}
