/**
 * Author: Alan Choque / lounger
 * Task: A. Imbalanced Array
 * Date: 11/19/2026 11:16:15 AM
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
    int n;
    cin >> n;
    vl a(n);
    in(a);
    ll sumamaxi = 0, sumamini = 0;
    stack<int> pila;
    for(int i = 0 ; i <= n; i++){
        while(!pila.empty() && (i == n || a[pila.top()] <= a[i])){
            int p = pila.top();
            pila.pop();
            int L = -1;
            if(!pila.empty()){
                L = pila.top();
            }
            int R = i;
            sumamaxi += 1LL * a[p] * (p - L) * (R - p);
        }
        if(i < n){
            pila.push(i);
        }
    }
    for(int i = 0; i <= n ;i++){
        while(!pila.empty() && (i == n || a[pila.top()] >= a[i])){
            int p = pila.top();
            pila.pop();
            int L = -1;
            if(!pila.empty()){
                L = pila.top();
            }
            int R = i;
            sumamini += 1LL * a[p] * (p - L) * (R - p);
        }
        if(i < n){
            pila.push(i);
        }
    }
    cout << sumamaxi - sumamini << endl;

}
