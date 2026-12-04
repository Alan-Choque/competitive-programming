/**
 * Author: Alan Choque / zoryn
 * Task: C2. Equal Multisets (Hard Version)
 * Date: 3/28/2026 11:49:26 AM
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
    int t;
    cin >> t;
    while(t--){
        int n, k;
        cin >> n >> k;
        vi a(n), b(n);
        in(a);
        in(b);
        bool ok = true;
        vector<bool> consta(k, true);
        map<int, int> freq;
        for(int i = 0; i < k; i++){
            for(int j = i + k; j < n; j+=k){
                if(a[j] != a[i]){
                    consta[i] = false;
                    break;
                }
            }
            if(consta[i]){
                freq[a[i]]++;
            }
        }
        for(int i = 0; i < k; i++){
            if(!consta[i]){
                for(int j = i; j < n; j+=k){
                    if(b[j] != -1 && b[j] != a[j]){
                        ok = false;
                        break;
                    }
                }
            }else{
                int valor  = -1;
                for(int j = i; j < n; j += k){
                    if(b[j] != -1){
                        if(valor == -1){
                            valor = b[j];
                        }else if(valor != b[j]){
                            ok = false;
                            break;
                        }
                    }
                }
                if(valor != - 1 && ok){
                    freq[valor]--;
                    if(freq[valor] < 0){
                        ok = false;
                    }
                }
            }
            if(!ok) break;
        }
        if(ok){
            cout << "YES\n";
        }else{
            cout << "NO\n";
        }
    }
    return 0;
}

