/**
 * Author: Alan Choque / lounger
 * Task: A. Boys and Girls
 * Date: 3/31/2026 8:35:40 AM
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
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    int b, g;
    cin >> b >> g;
    int mini = min(g , b);
    string s = "";
    fore(i, mini){
        if(g >= b){
            s+= "G";
            g--;
            s+= "B";
            b--;
        }else{
            s+= "B";
            b--;
            s+= "G";
            g--;
        }
    }
    if(b != 0){
        fore(i, b){
            s += "B";
        }
    }else if(g != 0){
        fore(i, g){
            s += "G";
        }
    }
    cout << s << endl;
}
