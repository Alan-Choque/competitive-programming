/**
 * Author: Alan Choque / lounger
 * Task: G. Twins
 * Date: 9/3/2026 11:35:34 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <pthread.h>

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
    vi a(n);
    int suma = 0;
    fore(i, n){
        cin >> a[i];
        suma += a[i];
    }
    sort(rall(a));
    int temp = 0, m = 0;
    fore(i, n){
        temp += a[i];
        int res = suma - temp;
        if(temp > res){
            m = i;
            break;
        }
    }
    cout << m + 1 << endl;

}

