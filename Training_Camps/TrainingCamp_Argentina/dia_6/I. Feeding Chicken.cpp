/**
 * Author: Alan Choque / lounger
 * Task: I. Feeding Chicken
 * Date: 7/27/2026 1:22:37 PM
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
    string letras = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    while(t--){
        int r, c, k;
        cin >> r >> c >> k;
        vector<string> a(r);
        queue<pair<int, int>> orden;
        vector<string> res(r, string(c, '.'));
        ll arroz = 0;
        fore(i, r){
            cin >> a[i];
        }
        fore(i, r){
            if(i % 2 == 0){
                fore(j, c){
                    if(a[i][j] == 'R'){
                        orden.push({i, j});
                        arroz++;
                    }
                }
            }else{
                foree(j, c){
                    if(a[i][j] == 'R'){
                        orden.push({i, j});
                        arroz++;
                    }
                }
            }
        }
        int gallina = 0;
        int cnt = 0;
        if(arroz == k){
            auto target = orden.front();
            orden.pop();
            fore(i, r){
                if(i % 2 == 0){
                    fore(j, c){
                        res[i][j] = letras[gallina];
                        if(i == target.ff && j == target.ss){
                            if(gallina < k - 1){
                                gallina++;
                                if(!orden.empty()){
                                    target = orden.front();
                                    orden.pop();
                                }
                            }
                        }
                    }
                }else{
                    foree(j, c){
                        res[i][j] = letras[gallina];
                        if(i == target.ff && j == target.ss){
                            if(gallina < k - 1){
                                gallina++;
                                if(!orden.empty()){
                                    target = orden.front();
                                    orden.pop();
                                }
                            }
                        }
                    }
                }
            }
        }else if(arroz < k){
            pii target = {-1, -1};
            if(!orden.empty()){
                target = orden.front();
                orden.pop();
            }
            int gallinaconA = arroz;
            fore(i, r){
                if(i % 2 == 0){
                    fore(j, c){
                        res[i][j] = letras[gallina];
                        if(i== target.ff && j == target.ss){
                            if(gallina < gallinaconA - 1){
                                gallina++;
                                if(!orden.empty()){
                                    target = orden.front();
                                    orden.pop();
                                }
                            }else{
                                gallina++;
                                if(gallina >= k){
                                    gallina = k - 1;
                                }
                                target = {-1, -1};
                            }
                        }else if(target.ff == -1 && gallina < k - 1){
                            gallina++;
                        }
                    }
                }else{
                    foree(j, c){
                        res[i][j] = letras[gallina];
                        if(i == target.ff && j == target.ss){
                            if(gallina < gallinaconA - 1){
                                gallina++;
                                if(!orden.empty()){
                                    target = orden.front();
                                    orden.pop();
                                }
                            }else{
                                gallina++;
                                if(gallina >= k){
                                    gallina = k - 1;
                                }
                                target = {-1, -1};
                            }
                        }else if(target.ff == -1 && gallina < k - 1){
                            gallina++;
                        }
                    }
                }
            }
        }else{
            int base = arroz/k;
            int sobra = arroz%k;
            int necesita = base + (gallina < sobra);
            pii target = orden.front();
            orden.pop();
            fore(i, r){
                if (i % 2 == 0) {
                    fore(j, c){
                        res[i][j] = letras[gallina];
                        if(i == target.ff && j == target.ss){
                            cnt++;
                            if(cnt == necesita && gallina < k - 1){
                                gallina++;
                                cnt=0;
                                necesita = base + (gallina < sobra);
                            }
                            if(!orden.empty()){
                                target = orden.front();
                                orden.pop();
                            }
                        }
                    }
                }else{
                    foree(j, c){
                        res[i][j] = letras[gallina];
                        if(i == target.ff && j == target.ss){
                            cnt++;
                            if(cnt == necesita && gallina < k - 1){
                                gallina++;
                                cnt = 0;
                                necesita = base + (gallina < sobra);
                            }
                            if(!orden.empty()){
                                target = orden.front();
                                orden.pop();
                            }
                        }
                    }
                }
            }
        }
        fore(i, r){
            cout << res[i] << endl;
        }
    }
}
