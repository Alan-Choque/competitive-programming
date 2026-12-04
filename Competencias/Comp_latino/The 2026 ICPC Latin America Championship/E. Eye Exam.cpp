/**
 * Author: Alan Choque / zoryn
 * Task: E. Eye Exam
 * Date: 3/7/2026 10:19:34 AM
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
    int t;
    cin >> t;
    ll lo = -(ll)4e18;
    ll hi = (ll)4e18;
    bool flag = true;
    while(t--){
        ll A,B;
        char C;
        cin >> A >> B >> C;
        ll s = A + B;
        if(C == 'A'){
            hi = min(hi,((s - 1)/2));
        }else if(C == 'B'){
            lo = max(lo, s / 2 + 1);
        }else{
            if(s % 2 == 1){
                flag = false;
            }else{
                ll m = s / 2;
                lo = max(lo, m);
                hi = min(hi, m);
            }
        }
    }
    if(!flag || lo > hi){
        cout << "*\n";
    }else{
        cout << lo << ' ' << hi << '\n';
    }
    return 0;
}
