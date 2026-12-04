/**
 * Author: Alan Choque / zoryn
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <new>

using namespace std;

#define ll long long
#define pb push_back
#define mp make_pair
#define ff first
//#define ss second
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


int segundos(const string& t){
    int hh = stoi(t.substr(0, 2));
    int mm = stoi(t.substr(3, 2));
    int ss = stoi(t.substr(6, 2));
    return hh * 3600 + 60 * mm + ss;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vi entrada(n), salida(m);    
    fore(i, n){
        string t;
        cin >> t;
        entrada[i] = segundos(t);
    }
    fore(i, m){
        string t;
        cin >> t;
        salida[i] = segundos(t);
    }
    int s;
    cin >> s;
    int mejor = INT_MAX;
    fore(i, n){
        fore(j, m){
            int diffi = salida[j] - entrada[i];
            if(diffi >= s) {
                mejor = min(diffi, mejor);
            }
            
        }
    }
    cout << (mejor == INT_MAX ? -1 : mejor) << endl;
    //diferencia >= tiempo dado? minimo entre diff y mejor?
    //diferencia entere salida entre entrada osea brute forece
}
