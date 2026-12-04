/**
 * Author: Alan Choque / lounger
 * Task: B. Predominant Frequency Division
 * Date: 7/6/2026 10:52:51 AM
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
    while(t--){
        int n;
        cin >> n;
        vi a(n);
        in(a);
        vi pref1(n + 1, 0);
        vi pref2(n + 1, 0);
        vi pref3(n + 1, 0);
        fore(i, n){
            pref1[i + 1] = pref1[i] + (a[i] == 1 ? 1 : 0);
            pref2[i + 1] = pref2[i] + (a[i] == 2 ? 1 : 0);
            pref3[i + 1] = pref3[i] + (a[i] == 3 ? 1 : 0);
        }
        bool ok = false;
        for(int i = 0; i <= n - 3; i++){
            int unosiz = pref1[i + 1] - pref1[0];
            int dosiz = pref2[i + 1] - pref2[0];
            int tresiz = pref3[i + 1] - pref3[0];
            if(unosiz < (dosiz + tresiz)){
                continue;
            }
            for(int j = i + 1; j <= n - 2; j++){
                int unoc = pref1[j + 1] - pref1[i + 1];
                int dosc = pref2[j + 1] - pref2[i + 1];
                int tresc = pref3[j + 1] - pref3[i + 1];
                if((unoc + dosc) >= tresc){
                    ok = true;
                    break;
                }
            }
            if(ok) break;
        }
        if(ok) cout << "YES\n";
        else cout << "NO\n";
    }
}
