/**
 * Author: Alan Choque / lounger
 * Task: M. Almost Difference
 * Date: 7/29/2026 12:32:11 PM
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

void print128(__int128 n) {
    if (n == 0) {
        cout << 0 << "\n";
        return;
    }
    if (n < 0) {
        cout << "-";
        n = -n;
    }
    string s = "";
    while (n > 0) {
        s += (char)('0' + (n % 10));
        n /= 10;
    }
    for (int i = s.length() - 1; i >= 0; i--) {
        cout << s[i];
    }
    cout << "\n";
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl a(n);
    in(a);
    __int128 suma = 0;
    __int128 pre = 0;
    map<ll, int> freq;
    fore(i, n){
        __int128 cur = (__int128)i * a[i] - pre;
        if(freq.count(a[i] - 1)){
            cur -= (__int128)freq[a[i] - 1] * 1;
        }
        if(freq.count(a[i] + 1)){
            cur -= (__int128)freq[a[i] + 1] * (-1);
        }
        suma += cur;
        pre += a[i];
        freq[a[i]]++;
    }
    print128(suma);
}
