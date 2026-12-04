/**
 * Author: Alan Choque / zoryn
 * Task: A
 * Date: 11/04/2026
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
//jiiiiiii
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
    vi v(3, 0);
    fore(i, t){
        string s;
        cin >> s;
        int x;
        cin >> x;
        if(s == "S") v[0] += x;
        else if(s == "M") v[1] += x;
        else v[2] += x;
    }
    int suma1 = (v[0] <= 6 && v[0] != 0 ? 1 : ceil((float)v[0] / 6));
    int suma2 = (v[1] <= 8 && v[1] != 0 ? 1 : ceil((float)v[1] / 8));
    int suma3 = (v[2] <= 12 && v[2] != 0 ? 1 : ceil((float)v[2] / 12));
    int sumaxd = suma1 + suma2 + suma3;
    cout << sumaxd << endl;

}
