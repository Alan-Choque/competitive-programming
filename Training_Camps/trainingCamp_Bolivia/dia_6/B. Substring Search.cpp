/**
 * Author: Alan Choque / lounger
 * Task: B. Substring Search
 * Date: 7/13/2026 3:53:30 PM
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
    vi sa;
    SuffixArray(const string& str){
        int n0 = str.size();
        vector<int> s(n0 + 1);
        for (int i = 0; i < n0; ++i) s[i] = (unsigned char)str[i] + 1;
        int n = n0 + 1, alphabet = max(258, n);
        vector<int> p(n), c(n), cnt(alphabet);
        for (int x : s) cnt[x]++;
        for (int i = 1; i < alphabet; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) p[--cnt[s[i]]] = i;
        c[p[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; ++i) {
            if (s[p[i]] != s[p[i - 1]]) classes++;
            c[p[i]] = classes - 1;
        }
        vector<int> pn(n), cn(n);
        for (int h = 0; (1 << h) < n; ++h) {
            int len = 1 << h;
            for (int i = 0; i < n; ++i) {
                pn[i] = p[i] - len;
                if (pn[i] < 0) pn[i] += n;
            }
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int x : pn) cnt[c[x]]++;
            for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; --i) p[--cnt[c[pn[i]]]] = pn[i];
            cn[p[0]] = 0;
            int nc = 1;
            for (int i = 1; i < n; ++i) {
                pair<int,int> a = {c[p[i]], c[(p[i] + len) % n]};
                pair<int,int> b = {c[p[i - 1]], c[(p[i - 1] + len) % n]};
                if (a != b) nc++;
                cn[p[i]] = nc - 1;
            }
            c.swap(cn);
            classes = nc;
        }
        sa.assign(p.begin() + 1, p.end());
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string t;
    cin >> t;
    SuffixArray suf(t);
    int q;
    cin >> q;
    while(q--){
        string s;
        cin >> s;
        int lo = 0, hi = SIZE(suf.sa);
        while(lo < hi){
            int mid = (lo + hi) >> 1;
            int pos = suf.sa[mid];
            int i = 0;
            while(i < SIZE(s) && pos + i < SIZE(t) && t[pos + i] == s[i]) i++;
            bool l;
            if(i == SIZE(s)) l = false;
            else if(pos + i == SIZE(t)) l = true;
            else l = t[pos + i] < s[i];
            if(l) lo = mid + 1;
            else hi = mid;
        }
        bool ok = false;
        if(lo < SIZE(suf.sa)){
            int pos = suf.sa[lo];
            ok = pos + SIZE(s) <= SIZE(t) && t.compare(pos, SIZE(s), s) == 0;
        }
        cout << (ok ? "Yes" : "No") << endl;
    }
}


