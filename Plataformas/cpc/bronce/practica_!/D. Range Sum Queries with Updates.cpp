/**
 * Author: Alan Choque / lounger
 * Task: D. Range Sum Queries with Updates
 * Date: 9/2/2026 7:36:46 PM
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

ll n, tam, q;
vl a;
vl bloques;

void update(int idx, ll value){
    int bloqueid = idx / tam;
    bloques[bloqueid] += (value - a[idx]);
    a[idx] = value;
}

ll query(int l, int r){
    ll sum = 0;
    int bloquel = l / tam;
    int bloquer = r / tam;
    if(bloquel == bloquer){
        for(int i = l; i <= r; i++) sum += a[i];
    }else{
        for(int i = l; i < (bloquel + 1) * tam; i++) sum += a[i];
        for(int i = bloquel + 1; i < bloquer; i++) sum += bloques[i];
        for(int i = bloquer * tam; i <= r; i++) sum += a[i];
    }
    return sum;
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> q;
    a.resize(n);
    tam = sqrt(n) + 1;
    bloques.assign(tam, 0);
    fore(i, n){
        cin >> a[i];
    }
    fore(i, n){
        bloques[i/tam] += a[i];
    }
    while(q--){
        int type;
        cin >> type;
        if(type == 1){
            int l, r;
            cin >> l >> r;
            l--; r--;
            cout << query(l, r) << endl;;
        }else{
            int a; ll value;
            cin >> a >> value;
            a--;
            update(a, value);
        }
    }
}
