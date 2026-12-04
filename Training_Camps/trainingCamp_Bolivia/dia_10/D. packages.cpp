/**
 * yg
 * Author: Alan Choque / lounger
 * Task: D. packages
 * Date: 7/17/2026 2:32:21 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
ll B;
vl cost;
vl a, b;
/*int particion(int bajo, int alto) {
    ll pivote = cost[alto];
    int i = bajo;
    for (int j = bajo; j < alto; j++) {
        if (cost[j] <= pivote) {
            swap(cost[i], cost[j]);
            i++;
        }
    }
    swap(cost[i], cost[alto]);
    return i;
}*/

ll calc(int k){
    if(k == 0){
        return 0LL;
    }
    fore(i, n){
        cost[i] = a[i] + 1LL * k * b[i];
    }
    if(k < n){
        nth_element(cost.begin(), cost.begin() + k, cost.end());   
    }
    ll sumamin = 0;
    fore(i, k){
        sumamin += cost[i];
        if(sumamin > B){
            return sumamin;
        }
    }
    return sumamin;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> B;
    a.resize(n);
    b.resize(n);
    in(a);
    in(b);
    cost.resize(n);
    int l = 0;
    int r = n;
    while(l < r){
        int mid = (l + r + 1) >> 1;
        if(calc(mid) <= B){
            l = mid;
        }else{
            r = mid - 1;
        }
    }
    cout << l << " " << calc(l) << endl;

}
