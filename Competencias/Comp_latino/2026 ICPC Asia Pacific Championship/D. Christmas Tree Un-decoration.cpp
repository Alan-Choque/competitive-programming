/**
 * Author: Alan Choque / zoryn
 * Task: D. Christmas Tree Un-decoration
 * Date: 3/8/2026 1:24:10 AM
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

struct Func {
    ll a, b;
    Func() : a(0), b(0) {}
    Func(ll a, ll b) : a(a), b(b) {}
};

Func merge(Func f, Func g) {
    return Func(max(f.a, f.b + g.a), f.b + g.b);
}

const int MAXN = 200005;
int head[MAXN], heavy[MAXN], parent_node[MAXN], depth[MAXN], pos[MAXN];
int top_node[MAXN], tree_size[MAXN], curr_pos;
vi adj[MAXN]; 
ll val[MAXN], dp[MAXN], light_sum[MAXN];
Func st[4 * MAXN];

void build(int node, int l, int r, const vi& rev) { 
    if (l == r) {
        int u = rev[l];
        st[node] = Func(val[u], light_sum[u]);
        return;
    }
    int mid = (l + r) / 2;
    build(2 * node, l, mid, rev);
    build(2 * node + 1, mid + 1, r, rev);
    st[node] = merge(st[2 * node], st[2 * node + 1]);
}

void update(int node, int l, int r, int idx, Func f) {
    if (l == r) {
        st[node] = f;
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid) update(2 * node, l, mid, idx, f);
    else update(2 * node + 1, mid + 1, r, idx, f);
    st[node] = merge(st[2 * node], st[2 * node + 1]);
}

Func query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return st[node];
    int mid = (l + r) / 2;
    if (qr <= mid) return query(2 * node, l, mid, ql, qr);
    if (ql > mid) return query(2 * node + 1, mid + 1, r, ql, qr);
    return merge(query(2 * node, l, mid, ql, qr), query(2 * node + 1, mid + 1, r, ql, qr));
}

int dfs_sz(int v) {
    tree_size[v] = 1;
    int max_sub = 0;
    for (int u : adj[v]) {
        depth[u] = depth[v] + 1;
        parent_node[u] = v;
        int sub_sz = dfs_sz(u);
        tree_size[v] += sub_sz;
        if (sub_sz > max_sub) {
            max_sub = sub_sz;
            heavy[v] = u;
        }
    }
    return tree_size[v];
}

void dfs_hld(int v, int c, vi& rev) { 
    top_node[v] = c;
    pos[v] = ++curr_pos;
    rev[pos[v]] = v;
    if (heavy[v] != -1) dfs_hld(heavy[v], c, rev);
    for (int u : adj[v]) {
        if (u != heavy[v]) dfs_hld(u, u, rev);
    }
}

void dfs_dp(int v) {
    dp[v] = 0;
    for (int u : adj[v]) {
        dfs_dp(u);
        if (u != heavy[v]) light_sum[v] += dp[u];
    }
    dp[v] = max(val[v], light_sum[v] + (heavy[v] != -1 ? dp[heavy[v]] : 0));
}

int tail[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (cin >> t) {
        while (t--) {
            int n, q;
            cin >> n >> q;
            for (int i = 1; i <= n; i++) {
                adj[i].clear();
                heavy[i] = -1;
                light_sum[i] = 0;
            }
            for (int i = 2; i <= n; i++) {
                int p; cin >> p;
                adj[p].pb(i); 
            }
            for (int i = 1; i <= n; i++) cin >> val[i];
            depth[1] = 0;
            parent_node[1] = 0;
            dfs_sz(1);
            curr_pos = 0;
            vi rev(n + 1); 
            dfs_hld(1, 1, rev);
            dfs_dp(1);
            for (int i = 1; i <= n; i++) {
                int v = rev[i];
                if (heavy[v] == -1) {
                    int curr = v;
                    while (curr != 0 && top_node[curr] == top_node[v]) {
                        tail[curr] = v;
                        curr = parent_node[curr];
                    }
                }
            }
            build(1, 1, n, rev);
            cout << query(1, 1, n, pos[1], pos[tail[1]]).a << "\n";
            while (q--) {
                int u; ll x;
                cin >> u >> x;
                val[u] = x;
                while (u != 0) {
                    int head_chain = top_node[u];
                    int p = parent_node[head_chain];
                    ll old_dp = query(1, 1, n, pos[head_chain], pos[tail[head_chain]]).a;
                    update(1, 1, n, pos[u], Func(val[u], light_sum[u]));
                    ll new_dp = query(1, 1, n, pos[head_chain], pos[tail[head_chain]]).a;
                    if (p != 0) {
                        light_sum[p] += new_dp - old_dp;
                        u = p;
                    } else {
                        break;
                    }
                }
                cout << query(1, 1, n, pos[1], pos[tail[1]]).a << "\n";
            }
        }
    }
    return 0;
}
