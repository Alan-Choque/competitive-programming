/**
 * Author: Alan Choque / zoryn
 * Task: E1. N-MEX (Constructive Version)
 * Date: 3/8/2026 12:00:23 PM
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

struct Fenwick{
    int n;
    vi bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}
    void add(int pos, int val){
        for(int i = pos + 1; i <= n; i += i & -i){
            bit[i] += val;
        }
    }
    int sum(int pos){
        if(pos < 0) return 0;
        int res = 0;
        for(int i = min(pos + 1, n); i > 0; i -= i & -i){
            res += bit[i];
        }
        return res;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
    int n;
    cin >> n;
    vi a(n);
    vi cnt(n + 1, 0);
    fore(i, n){
        cin >> a[i];
        if(a[i] >= 0 && a[i] <= n) cnt[a[i]]++;
    }
    set<int> disp;
    fore(x, n + 1){
        if(cnt[x] == 0) disp.insert(x);
    }
    vector<bool> usado(n + 1, false);
    Fenwick fw(n + 2);
    vi b(n);
    int relleno = n  + 1;
    bool flag = true;
    fore(i, n){
        int ai = a[i];
        int p = ai - ( n - 1 - i);
        if(p < 0 || p > i + 1){
            flag = false;
            break;
        }
        int act = (ai <= 0) ? 0 : fw.sum(ai  - 1);
        if(act > p || act < p -1){
            flag = false;
            break;
        }
        if(act == p - 1){
            auto it = disp.lower_bound(ai);
            if(it == disp.begin()){
                flag = false;
                break;
            }
            it--;
            int x = *it;
            b[i] = x;
            disp.erase(it);
            usado[x] = true;
            fw.add(x, 1);
        }else{
            b[i] = relleno;
        }
        if(ai >= 0 && ai <= n){
            cnt[ai]--;
            if(cnt[ai] == 0 && !usado[ai]){
                disp.insert(ai);
            }
        }
    }
    if(!flag){
        cout << "NO\n";
    }else{
        cout << "YES\n";
        fore(i, n){
            cout << b[i] << " ";
        }
        cout << endl;
    }
    }
    return 0;
}
