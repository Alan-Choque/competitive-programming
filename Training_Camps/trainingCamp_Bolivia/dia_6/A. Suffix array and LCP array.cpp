/**
 * Author: Alan Choque / lounger
 * Task: A. Suffix array and LCP array
 * Date: 7/13/2026 2:47:05 PM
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

struct SuffixArray{
    vi sa, r, lcp;
    SuffixArray(const string& s){
        vi a(SIZE(s));
        fore(i, SIZE(s)){
            a[i] = (unsigned char)s[i] + 1;
        }
        build(a);
    }
    SuffixArray(const vi& a){
        build(a);
    }
    void build(const vi& in){
        int n0 = SIZE(in);
        vi vale = in;
        sort(all(vale));
        vale.erase(unique(all(vale)), vale.end());
        vi s(n0 + 1);
        fore(i, n0) s[i] = lower_bound(all(vale), in[i]) - vale.begin() + 1;
        s[n0] = 0;
        int n = SIZE(s);
        vi p(n), c(n);
        int alp = max(n, SIZE(vale) + 1);
        vi cnt(alp);
        for(int x : s) cnt[x]++;
        for(int i = 1; i < alp; i++) cnt[i] += cnt[i - 1];
        for(int i = n - 1;  i >= 0; i--) p[--cnt[s[i]]] = i;
        c[p[0]] = 0;
        int cl = 1;
        for(int i = 1 ; i < n; i++){
            if(s[p[i]] != s[p[i - 1]]) cl++;
            c[p[i]] = cl - 1;
        }
        vi pn(n), cn(n);
        for(int h = 0; (1 << h) < n; h++){
            int len = 1 << h;
            fore(i, n){
                pn[i] = p[i] - len;
                if(pn[i] < 0) pn[i] += n;
            }
            fill(cnt.begin(), cnt.begin() + cl, 0);
            for(int x : pn) cnt[c[x]]++;
            for(int i = 1; i < cl; i++) cnt[i] += cnt[i - 1];
            for(int i = n - 1; i >= 0; i--){
                p[--cnt[c[pn[i]]]] = pn[i];
            }
            cn[p[0]] = 0;
            int ncl = 1;
            for(int i = 1; i < n; i++){
                pii cur = {c[p[i]],  c[(p[i] + len) % n]};
                pii prv = {c[p[i - 1]], c[(p[i - 1] + len) % n]};
                if(cur != prv) ncl++;
                cn[p[i]] = ncl - 1;
            }
            c.swap(cn);
            cl = ncl;
        }
        sa.assign(p.begin() + 1, p.end());
        r.assign(n0, 0);
        fore(i, n0) r[sa[i]] = i;
        lcp.assign(max(0, n0 - 1), 0);
        int k = 0;
        fore(i, n0){
            int ra = r[i];
            if(ra == n0 - 1){
                k = 0;
                continue;
            }
            int j = sa[ra + 1];
            while(i + k < n0 && j + k < n0 && in[i + k] == in[j + k]) k++;
            lcp[ra] = k;
            if(k) k--;
        }
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    SuffixArray suf(s);
    for(int x : suf.sa) cout << x << " ";
    cout << '\n';
    for(int x : suf.lcp) cout << x << " ";
    cout << '\n';
    
}
