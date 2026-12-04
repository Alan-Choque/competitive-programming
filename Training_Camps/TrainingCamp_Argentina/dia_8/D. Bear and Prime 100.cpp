/**
 * Author: Alan Choque / lounger
 * Task: D. Bear and Prime 100
 * Date: 7/29/2026 1:03:44 PM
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
    vi preg = {2, 3, 5, 7, 11, 13,  17, 19, 23, 29, 31, 37, 41, 43, 47, 4, 9, 25, 49};
    int cnt = 0;
    for(int x : preg){
        cout << x << endl;
        string res;
        cin >> res;
        if(res == "yes"){
            cnt++;
        }
    }
    if(cnt >= 2){
        cout << "composite\n";
    }else{
        cout << "prime\n";
    }
}

