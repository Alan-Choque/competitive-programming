/**
 * Author: Alan Choque / zoryn
 * Task: A. 1-1
 * Date: 3/8/2026 10:37:20 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <new>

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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n ;
        string s;
        cin >> s;
        int totalmin=0, totalmax =0;
        fore(i, n){
            if(s[i] == '1'){
                int j = i;
                int ultimo = i;
                int unos = 1;
                while(true){
                    if(ultimo + 1 < n && s[ultimo + 1] == '1'){
                        ultimo++;
                        unos++;
                    }else if(ultimo + 2 < n && s[ultimo + 2] == '1'){
                        ultimo += 2;
                        unos++;
                    }else{
                        break;
                    }
                }
                int len = ultimo - i + 1;
                totalmax += len;
                totalmin += (len + 2) / 2;
                i = ultimo;
            }
        }
        cout << totalmin << " " << totalmax << endl;
       
    }
}
