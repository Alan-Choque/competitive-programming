/**
 * Author: Alan Choque / lounger
 * Task: I. The Number of Subpermutations
 * Date: 7/28/2026 5:11:35 PM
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

const int INF = 1e9;

struct Nodo{
    int mn;
    int cnt;
    int lazy;
};

struct SegmentTree{
    int n;
    vector<Nodo> tree;
    SegmentTree(int n) : n(n){
        tree.resize(4 * n + 5);
        build(1, 1, n);
    }
    Nodo mergeNodo(Nodo a, Nodo b){
        Nodo res;
        res.mn = min(a.mn, b.mn);
        res.cnt = 0;
        res.lazy = 0;
        if(a.mn == res.mn) res.cnt += a.cnt;
        if(b.mn == res.mn) res.cnt += b.cnt;
        return res;
    }
    void build(int nodo, int l, int r){
        tree[nodo].lazy = 0;
        if(l == r){
            tree[nodo] = {INF, 1, 0};
            return;
        }
        int mid = (l + r) / 2;
        build(nodo * 2, l, mid);
        build(nodo * 2 + 1, mid + 1, r);
        tree[nodo] = mergeNodo(tree[nodo * 2], tree[nodo * 2 + 1]);
    }
    void apply(int nodo, int v){
        tree[nodo].mn += v;
        tree[nodo].lazy += v;
    }
    void push(int nodo){
        if(tree[nodo].lazy == 0) return;
        apply(nodo * 2, tree[nodo].lazy);
        apply(nodo * 2 + 1, tree[nodo].lazy);
        tree[nodo].lazy = 0;
    }
    void update(int nodo, int l, int r, int ql, int qr, int v){
        if(qr < l || r < ql) return;
        if(ql <= l && r <= qr){
            apply(nodo, v);
            return;
        }
        push(nodo);
        int mid = (l + r) / 2;
        update(nodo * 2, l, mid, ql, qr, v);
        update(nodo * 2 + 1, mid + 1, r, ql, qr, v);
        tree[nodo] = mergeNodo(tree[nodo * 2], tree[nodo * 2 + 1]);
    }

    void update(int l, int r, int v){
        if(l > r) return;
        update(1, 1, n, l, r, v);
    }

    void setPoint(int nodo, int l, int r, int pos, int v){
        if(l == r){
            tree[nodo] = {v, 1, 0};
            return;
        }
        push(nodo);
        int mid = (l + r) / 2;
        if(pos <= mid){
            setPoint(nodo * 2, l, mid, pos, v);
        }else{
            setPoint(nodo * 2 + 1, mid + 1, r, pos, v);
        }
        tree[nodo] = mergeNodo(tree[nodo * 2], tree[nodo * 2 + 1]);
    }

    void setPoint(int pos, int v){
        setPoint(1, 1, n, pos, v);
    }

    Nodo query(int nodo, int l, int r, int ql, int qr){
        if(qr < l || r < ql){
            return {INF, 0, 0};
        }
        if(ql <= l && r <= qr){
            return tree[nodo];
        }
        push(nodo);
        int mid = (l + r) / 2;
        Nodo izq = query(nodo * 2, l, mid, ql, qr);
        Nodo der = query(nodo * 2 + 1, mid + 1, r, ql, qr);
        return mergeNodo(izq, der);
    }

    Nodo query(int l, int r){
        return query(1, 1, n, l, r);
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vi a(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    SegmentTree st(n);
    vi freq(n + 1, 0);
    vi pi;
    int izq = 1;
    ll res = 0;
    for(int r = 1; r <= n; r++){
        st.update(1, r - 1, -1);
        while(!pi.empty() && a[pi.back()] <= a[r]){
            int pos = pi.back();
            pi.pop_back();
            int limite = pi.empty() ? 1 : pi.back() + 1;
            st.update(limite, pos, a[r] - a[pos]);
        }
        pi.pb(r);
        st.setPoint(r, a[r] - 1);
        freq[a[r]]++;
        while(freq[a[r]] > 1){
            freq[a[izq]]--;
            izq++;
        }
        Nodo resp = st.query(izq, r);
        if(resp.mn == 0){
            res += resp.cnt;
        }
    }
    cout << res << '\n';
    return 0;
}
