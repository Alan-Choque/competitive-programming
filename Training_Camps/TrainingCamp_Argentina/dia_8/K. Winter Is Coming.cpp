/**
 * Author: Alan Choque / lounger
 * Task: K. Winter Is Coming
 * Date: 7/29/2026 4:23:06 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <new>
#include <queue>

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
    int n, k;
    cin >>n >> k;
    vi a(n);
    in(a);
    int nega = 0;
    fore(i, n){
        if(a[i] < 0){
            nega++;
        }
    }
    if(nega > k){
        cout << -1 << endl;
        return 0;
    }
    if(nega == 0){
        cout << 0 << endl;
        return 0;
    }
    int cam = 0;
    int ult = -1;
    vi huecos;
    fore(i, n){
        if(a[i] < 0){
            if(ult == -1){
                cam += 2;
            }else if(i != ult + 1){
                cam += 2;
                huecos.pb(i - ult - 1);
            }
            ult = i;
        }
    }
    int sob = k - nega;
    sort(all(huecos));
    for(int h : huecos){
        if(sob >= h){
            sob -= h;
            cam -= 2;
        }
    }
    int f = n - ult - 1;
    if(sob >= f){
        cam--;
    }
    cout << cam << endl;
}
