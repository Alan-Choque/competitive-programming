/**
 * Author: Alan Choque / lounger
 * Task: D. Precision Alignment
 * Date: 10/7/2026 11:45:25 AM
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

struct labo{
    ll a, b, c;
};

int minimo(vector<labo> &labos){
    int id = 0;
    for(int i = 1;  i < SIZE(labos); i++){
        if(labos[i].a + labos[i].b + labos[i].c < labos[id].a + labos[id].b + labos[id].c){
            id = i;
        }
    }
    return id;
}

int sgn(ll x){
    if(x > 0) return 1;
    if(x < 0) return -1;
    return 0;
}

int sgnmaxi(ll a, ll b, ll c){  
    int op1 = sgn(a - b);
    int op2 = sgn(a - c);
    int op3 = sgn(b - c);
    if(op1 >= op2 && op1 >= op3) return 1;
    if(op2 >= op1 && op2 >= op3 ) return 2;
    return 3;
};

bool subo(labo &x){
    if(sgn(x.a - x.b) == 1) return true;
    if(sgn(x.a - x.c) == 1) return true;
    if(sgn(x.b - x.c) == 1) return true;
    return false;
}

ll suma(labo &x){
    return x.a + x.b + x.c;
}

ll costo(labo &x, ll target){
    ll actual = suma(x);
    if(actual >= target) return 0;
    if(x.a == x.b && x.b == x.c){
        return (ll)4e18;
    }
    ll falta = target - actual;
    if(subo(x)){
        return falta;
    }
    ll desq = (ll)4e18;
    if(x.a < x.c){
        desq = min(desq, x.b - x.a + 1);
    }
    if(x.a < x.b){  
        desq = min(desq, x.c - x.b + 1);
    }
    return falta + 2 * desq;
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        ll k;
        cin >> n >> k;
        vector<labo> labos(n);
        fore(i, n){
            cin >> labos[i].a >> labos[i].b >> labos[i].c;
        }
        int id = minimo(labos);
        ll lo = suma(labos[id]);
        ll hi = lo + k + 1;
        while(lo + 1 < hi){
            ll mid = lo + (hi - lo) / 2;
            ll op = 0;
            fore(i, n){
                ll c = costo(labos[i], mid);
                if(c > k || op > k - c){
                    op = k + 1;
                    break;
                }
                op += c;
            }
            if(op <= k){
                lo = mid;
            }else{
                hi = mid;
            }
        }
        cout << lo << endl;
    }
}
