/**
 * Author: Alan Choque / zoryn
 * Task: C. Where's My Water?
 * Date: 3/8/2026 11:28:03 AM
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
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, h;
        cin >> n >> h;
        vi a(n);
        in(a);
        vvi mx(n, vi(n));
        fore(i, n){
            int actmax = 0;
            for(int j = i; j < n; j++){
                actmax = max(actmax, a[j]);
                mx[i][j] = actmax;
            }
        }
        vvl prefDer(n, vl(n, 0));
        vvl prefIzq(n, vl(n, 0));
        vl fuerzaIzq(n, 0);
        vl fuerzaDer(n, 0);
        fore(p , n){
            ll s = 0;
            for(int r = p; r < n; r++){
                s += (h - mx[p][r]);
                prefDer[p][r] = s;
            }
            s = 0;
            for(int l = p; l >= 0; l--){
                s += (h - mx[l][p]);
                prefIzq[p][l] = s;
            }
            ll solo = (h - a[p]);
            fuerzaIzq[p] = prefIzq[p][0] - solo;
            fuerzaDer[p] = prefDer[p][n - 1] - solo;
        }
        ll mejor = 0;
        fore(p , n){
            int corte = p;
            for(int q = p; q < n; q++){
                while(corte + 1 <= q && mx[p][corte + 1] <= mx[corte + 1][q]){
                    corte++;
                }
                ll medioIzq = prefDer[p][corte];
                ll medioDer = (corte + 1 <= q) ? prefIzq[q][corte + 1] : 0;
                ll act = fuerzaIzq[p] + fuerzaDer[q] + medioIzq + medioDer;
                if(act > mejor) mejor = act;
            }
        }
        cout << mejor << endl;
    }
}
