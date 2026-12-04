/**
 * Author: Alan Choque / lounger
 * Task: R. Pasha Maximizes
 * Date: 7/9/2026 4:46:12 PM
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
    string a;
    int k;
    cin >> a >> k;
    int pos = 0, d = 0;
    if(k <= 0){
        cout << a << endl;
        return 0;
    }
    for(int i = 0; i < SIZE(a) && k > 0; i++){
        int pos = i;
        for(int j = i; j < SIZE(a) && j - i <= k; j++){
            if(a[j] > a[pos]){
                pos = j;
            }
        }
        for(int j = pos; j > i; j--){
            swap(a[j], a[j - 1]);
        }
        k -= pos - i;
    }
    cout << a << endl;
}
