/**
 * Author: Alan Choque / zoryn
 * Task: E. Parallel Sums
 * Date: 3/8/2026 1:13:27 AM
 * "Code beyond limits, Road to World Finals."
 */
#include <bits/stdc++.h>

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

const int MAXN = 200005;
ll A_orig[MAXN];
int lg[MAXN];

ll flat_A[MAXN];
int start_pos[MAXN];
ll st_val[19][MAXN];

vvl Pref;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    lg[1] = 0;
    for (int i = 2; i < MAXN; i++) lg[i] = lg[i / 2] + 1;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vl s(n - m + 2);
    for (int i = 1; i <= n - m + 1; i++) cin >> s[i];
    for (int c = 1; c <= m; c++) A_orig[c] = 0;
    for (int i = 1; i <= n - m; i++) {
        A_orig[i + m] = A_orig[i] + s[i + 1] - s[i];
    }
    int B = 600;
    if (m <= B) {
        int curr_pos = 1;
        for (int c = 1; c <= m; c++) {
            start_pos[c] = curr_pos;
            for (int i = c; i <= n; i += m) {
                flat_A[curr_pos++] = A_orig[i];
            }
        }
        for (int i = 1; i <= n; i++) st_val[0][i] = flat_A[i];
        for (int j = 1; j <= lg[n]; j++) {
            for (int i = 1; i + (1 << j) - 1 <= n; i++) {
                st_val[j][i] = max(st_val[j - 1][i], st_val[j - 1][i + (1 << (j - 1))]);
            }
        }
    } else {
        int K_max = n / m;
        Pref.resize(K_max + 3);
        vl M_curr(n + 1);
        for (int i = 1; i <= n; i++) M_curr[i] = A_orig[i];
        for (int k = 1; k <= K_max + 1; k++) {
            int max_i = n - (k - 1) * m;
            if (max_i < 0) max_i = 0;
            Pref[k].assign(max_i + 2, 0);
            for (int i = 1; i <= max_i; i++) {
                if (k > 1) {
                    M_curr[i] = max(M_curr[i], A_orig[i + (k - 1) * m]);
                }
                Pref[k][i] = Pref[k][i - 1] + M_curr[i];
            }
        }
    }
    int q;
    cin >> q;
    fore(query_idx, q) {
        int l, r;
        cin >> l >> r;
        int L = r - l + 1;
        if (L < m) {
            cout << "unbounded\n";
            continue;
        }
        ll sum_M = 0;
        if (m <= B) {
            for (int c = 1; c <= m; c++) {
                int first_k = (l - c + m - 1) / m;
                int first_idx = c + first_k * m;
                if (first_idx < l) first_idx += m;
                int last_k = (r - c) / m;
                int last_idx = c + last_k * m;
                if (first_idx > last_idx) continue;
                int flat_pos1 = start_pos[c] + (first_idx - c) / m;
                int flat_pos2 = start_pos[c] + (last_idx - c) / m;
                int count = flat_pos2 - flat_pos1 + 1;
                int j = lg[count];
                ll local_max = max(st_val[j][flat_pos1], st_val[j][flat_pos2 - (1 << j) + 1]);
                sum_M += local_max;
            }
        } else {
            int k = L / m;
            int rem = L % m;
            if (rem > 0) sum_M += Pref[k + 1][l + rem - 1] - Pref[k + 1][l - 1];
            if (m - rem > 0) sum_M += Pref[k][l + m - 1] - Pref[k][l + rem - 1];
        }
        ll num = s[1] + sum_M;
        ll final_res;
        if (num >= 0) final_res = (num + m - 1) / m;
        else final_res = num / m;
        
        cout << final_res << "\n";
    }
    return 0;
}
