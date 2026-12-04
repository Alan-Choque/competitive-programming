/**
 * Author: Alan Choque / lounger
 * Task: C. K Is Important
 * Date: 9/26/2026 11:24:08 AM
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

int n;
vi bit;
void add(int idx, int val){
    while(idx <= n){
        bit[idx] += val;
        idx += idx & -idx;
    }
}

int sum(int idx){
    int res = 0;
    while(idx > 0){
        res += bit[idx];
        idx -= idx & -idx;
    }
    return res;
}

int vivo(int k){
    int l = 1;
    int r = n;
    int res = n;
    while(l <= r){
        int mid = (l + r) / 2;
        if(sum(mid) >= k){
            res = mid;
            r = mid - 1;
        }else{
            l = mid + 1;
        }
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int k;
        cin >> n >> k;
        vi a(n);
        in(a);
        bit.assign(n + 1, 0);
        for(int i = 1; i <= n; i++){
            add(i, 1);
        }
        int tam = n;
        ll res = 0;
        while(tam > k - 1){
            int izq = vivo(k);
            int der = vivo(tam - k + 1);
            int pos = 0;
            if(a[izq - 1] > a[der - 1]){
                pos = izq;
            }else{
                pos = der;
            }
            res += a[pos - 1];
            add(pos, -1);
            tam--;
        }
        cout << res << endl;
    }
}
