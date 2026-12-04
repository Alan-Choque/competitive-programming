/**
 * Author: Alan Choque / zoryn
 * Task: G. GATA-CAT
 * Date: 3/7/2026 12:13:31 PM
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

string esque;
vl nAT, nATA;
int L;

void precal(){
    auto addBloque = [&](int a, int t){
        esque += string(a, 'A');
        esque += string(t, 'T');
    };
    addBloque(40, 40);
    addBloque(40, 40);
    addBloque(40, 40);
    addBloque(15, 15);
    addBloque(5, 5);
    addBloque(2, 2);
    esque += "ATA";
    L = esque.length();
    nAT.assign(L+1,0);
    nATA.assign(L+1,0);
    ll nA = 0, nT = 0, nTA = 0;
    ll actnAt = 0, actnATA = 0;
    foree(i, L){
        if(esque[i] == 'A'){
            nA++;
            actnAt += nT;
            actnATA += nTA;
        }else if(esque[i] == 'T'){
            nT++;
            nTA += nA;
        }
        nAT[i] = actnAt;
        nATA[i] = actnATA;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precal();
    int t;
    cin >> t;
    while(t--){
        ll G ,C;
        cin >> G >> C;
        string res = "";
        ll remC = C, remG = G;
        fore(i, L + 1){
            while(remG >= nATA[i] && nATA[i] > 0){
                res += 'G';
                remG -= nATA[i];
            }
            while(remC >= nAT[i] && nAT[i] > 0){
                res += 'C';
                remC -= nAT[i];
            }
            if(i < L){
                res += esque[i];
            }
        }
        cout << res << "\n";
    }
}
