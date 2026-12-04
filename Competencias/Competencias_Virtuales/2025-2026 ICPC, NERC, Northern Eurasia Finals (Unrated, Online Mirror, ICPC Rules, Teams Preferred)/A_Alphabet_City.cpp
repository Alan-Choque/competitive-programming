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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m;
    cin >> n >> m;
    vector<string> v(n);
    in(v);
    vvi callesCont(n, vector<int> (26, 0));
    vl total(26, 0);
    fore(i, n){
        for(char c : v[i]){
            int index = c - 'A';
            callesCont[i][index]++;
            total[index]++;
        }
    }
    fore(i, n){
        ll max_k = 2e18;
        bool possible = true;
        fore(c, 26){
            ll necesitoPerdido = callesCont[i][c];
            if(necesitoPerdido == 0) continue;
            ll otros = total[c] - necesitoPerdido;
            if( otros == 0){
                possible = false;
                break;
            }
            ll disponibles = otros * m;
            ll restantes = disponibles - necesitoPerdido;
            if(restantes < 0){
                possible = false;
                break;
            }
            ll k = restantes / otros;
            if(k < max_k){
                max_k = k;
            }
        }
        if(!possible){
            cout << -1 << " ";
        }else{
            cout << max_k << " ";
        }
    }
    cout << endl;
    return 0;
}