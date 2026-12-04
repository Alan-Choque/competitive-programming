/**
 * Author: Alan Choque / lounger
 * Task: I. Third Group Exam
 * Date: 7/16/2026 2:33:31 PM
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
    int n, x , y;
    cin >> n >> x >> y;
    vl a(n);
    in(a);
    vl b(n);
    in(b);
    vii s;
    ll suma = 0;
    fore(i, n){
        suma += b[i];
        s.pb({a[i] - b[i], i});
    }
    sort(rall(s));
    int res = -1;
    int actual = suma;
    int cant = x;
    fore(i, n + 1){
        if(i >= x && i <= n - y){
            if(actual > res){
                res = actual;
                cant = i;
            }
        }
        if(i < n){
            actual += s[i].ff;
        }
    }
    string resp(n, 'P');
    fore(i, cant){
        resp[s[i].ss] = 'T';
    }
    cout << res << endl;
    fore(i, n){
        cout << resp[i] << " ";
    }
    cout << endl;
}
