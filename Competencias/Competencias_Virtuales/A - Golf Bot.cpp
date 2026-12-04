/**
 * Author: Alan Choque / lounger
 * Task: A - Golf Bot
 * Date: 10/16/2026 5:38:03 PM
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

ll coe[26];
bool eq[26], visited[26];
vi l;

bool ok(vi &p){
    ll sum = 0;
    for(int i = 0; i < SIZE(l); i++){
        int c = l[i];
        if(p[i] == 0 && eq[c]) return false;
        sum += coe[c] * p[i];
    }
    return sum == 0;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vector<string> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
        eq[a[i][0] - 'A'] = true;
        for(char c : a[i]){
            visited[c - 'A'] = true;
        }
    }
    for(int i = 0; i < 26; i++){
        if(visited[i]) l.pb(i);
    }
    for(int i = 0; i < n; i++){
        ll pot = 1;
        for(int j = SIZE(a[i]) - 1; j >= 0; j--){
            int c = a[i][j] - 'A';
            if(i == n - 1) coe[c] -= pot;
            else coe[c] += pot;
            pot *= 10;
        }
    }
    vi p = {0,1,2,3,4,5,6,7,8,9};
    ll res = 0;
    do{
        if(ok(p)) res++;
    }while(next_permutation(all(p)));
    ll fact = 1;
    for(int i = 2; i <= 10 - SIZE(l); i++){
        fact *= i;
    }
    cout << res / fact << '\n';
    return 0;
}
