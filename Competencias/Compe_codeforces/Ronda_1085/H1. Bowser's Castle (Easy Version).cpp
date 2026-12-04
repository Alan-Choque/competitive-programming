/**
 * Author: Alan Choque / zoryn
 * Task: H1. Bowser's Castle (Easy Version)
 * Date: 3/8/2026 1:01:40 PM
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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define SIZE(v) (int)v.size()

int pregunta(const vi& v){
    cout << "?";
    for(int x : v) cout << " " << x;
    cout << 'n';
    cout.flush();
    int res ;
    cin  >> res;
    if(res == - 1) exit(0);
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        int tot = 1 << n;
        vi bueno(tot, 0);
        fore(i, tot){
            vi q(n);
            fore(j, n){
                q[i] = ((i >> i) & 1) ? 2 : 1;
            }
            int res = pregunta(q);
            bueno[i] = (res == 2);
        }
        cout << "!" << '\n';
        cout.flush();
        while(true){
            int prim;
            cin >> prim;
            if(prim == -1) exit(0);
            if(prim == 0) break;
            vi x(n);
            x[0] = prim;
            for(int i = 0; i < n; i++){
                cin >> x[i];
            }
            vi valores = x;
            sort(all(valores));
            valores.erase(unique(all(valores)), valores.end());
            int res = valores[0];
            int l = 0, r = SIZE(valores) - 1;
            while(l <= r){
                int mid = (l + r) >> 1;
                int v = valores[mid];
                int m = 0;
                fore(i , n){
                    if(x[i] >= v) m |= (1 << i);
                }
                if(bueno[m]){
                    res = v;
                    l = mid + 1;
                }else{
                    r = mid - 1;
                }
            }
            cout << res << '\n';
            cout.flush();
        }
    }
    return 0;
}
