#include <bits/stdc++.h>
using namespace std;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define pb push_back
#define all(v) (v).begin(), (v).end()
#define sz(v) (int)(v).size()
#define fore(i, n) for(int i = 0; i < (int)(n); i++)
#define foree(i, n) for(int i = (int)(n) - 1; i >= 0; i--)

const int MAX_PAQ = 250005;
const int MAX_NODES = 25;
const int MAX_CORES = 75;

static const ll T_LIMIT = 10000000LL;
static const ll PANIC_T = 8500000LL;
static const ll URG_WIN = 1200LL;
static const ll URG_WIN2 = 2400LL;
static const ll URG_HARD = 600LL;
static const ll CRIT_NEAR = 25000LL;

struct Paq {
    ll t_lleg, limite, disp, est, slack_val;
    int id, tipo, paso, ult_core, mask;
    int mask_extra;
    int home_core;
    bool ready_for_q, has_q;
};

Paq pool[MAX_PAQ];
int pool_ptr = 0;

inline Paq* newPaq() { return &pool[pool_ptr++]; }

inline bool cmp_slack(Paq* a, Paq* b) { return a->slack_val > b->slack_val; }
inline bool cmp_disp(Paq* a, Paq* b) { return a->disp > b->disp; }

struct FastPQ {
    vector<Paq*> q;
    FastPQ() { q.reserve(5000); }
    void push(Paq* p) { q.pb(p); push_heap(all(q), cmp_slack); }
    Paq* top() { return q.empty() ? NULL : q.front(); }
    void pop() { pop_heap(all(q), cmp_slack); q.pop_back(); }
    bool empty() { return q.empty(); }
    int size() { return (int)q.size(); }
    void clear() { q.clear(); }
} q[MAX_NODES], hopq[MAX_NODES];

struct FastPQDisp {
    vector<Paq*> q;
    FastPQDisp() { q.reserve(5000); }
    void push(Paq* p) { q.pb(p); push_heap(all(q), cmp_disp); }
    Paq* top() { return q.empty() ? NULL : q.front(); }
    void pop() { pop_heap(all(q), cmp_disp); q.pop_back(); }
    bool empty() { return q.empty(); }
    int size() { return (int)q.size(); }
    void clear() { q.clear(); }
} fut[MAX_NODES];

static Paq* candidate_buf[1024];
static int ord_idx[1024];

int rutas[8][55], len[8], cap[MAX_NODES], c_base[MAX_NODES][155], esp[8];
int n_cores, c_sw, c_r, N, proc, acep;
ll t_act, fin_core[MAX_CORES];
ll min_rem_loose[8][55];
ll min_rem_tight[8][55];
int suf8[8][55];
ll sum_esp, worst_extra;
bool is_free[MAX_CORES];

static vector<int> free_cores_list;
static vector<Paq*> rejected_buf;
static vector<Paq*> final_batch;
static vector<int> out_ids;
static vector<int> interesting_cores;
static vector<int> check_list;

static ll obs_sum_extra = 0;
static int obs_cnt_extra = 0;
static ll est_mask_extra = 0;

static bool g_scan_all = false;
static bool g_force_flush = false;
static bool g_urgent_mode = false;
static ll g_last_arrive = 0;

inline ll clamp_ll(ll x, ll lo, ll hi) { return (x < lo ? lo : (x > hi ? hi : x)); }

inline void update_est_extra(ll x) {
    obs_sum_extra += x;
    obs_cnt_extra++;
    ll prior = (ll)(sum_esp / 8) * 3;
    ll avg = (obs_cnt_extra ? obs_sum_extra / obs_cnt_extra : prior);
    if (obs_cnt_extra < 12) est_mask_extra = prior;
    else est_mask_extra = (avg * 3 + prior) / 4;
    est_mask_extra = clamp_ll(est_mask_extra, 0, worst_extra);
}

inline void add_unique_vec(vector<int>& v, int x) {
    if (x < 1 || x > n_cores) return;
    for (int y : v) if (y == x) return;
    v.pb(x);
}

inline int mask_extra_calc(int m) {
    int e = 0;
    fore(b, 8) if ((m >> b) & 1) e += esp[b];
    return e;
}

// FIX 1: switch ONLY if reassigned; first assignment (ult_core == -1) has NO cswitch.
inline bool is_switch(Paq* p, int core) {
    return (p->ult_core != -1 && p->ult_core != core);
}

inline ll rem_after_step(Paq* p, int nx, bool tight) {
    int t = p->tipo;
    if (nx >= len[t]) return 0;
    ll rem = tight ? min_rem_tight[t][nx] : min_rem_loose[t][nx];
    if (suf8[t][nx] > 0) {
        ll extra = (p->has_q ? (ll)p->mask_extra : est_mask_extra);
        rem += (ll)suf8[t][nx] * extra;
    }
    return rem;
}

inline ll slack_tight(Paq* p) {
    int nx = p->paso + 1;
    return p->limite - rem_after_step(p, nx, true);
}

inline ll slack_now(Paq* p) {
    ll s = p->slack_val;
    if (p->limite - t_act <= CRIT_NEAR) s = min(s, slack_tight(p));
    return s;
}

inline void recalc(Paq* p) {
    int t = p->tipo;
    ll base = min_rem_loose[t][p->paso];
    if (suf8[t][p->paso] > 0) {
        ll extra = (p->has_q ? (ll)p->mask_extra : est_mask_extra);
        base += (ll)suf8[t][p->paso] * extra;
    }
    p->est = base;
    int nx = p->paso + 1;
    ll rem_after = rem_after_step(p, nx, false);
    p->slack_val = p->limite - rem_after;
}

inline void pre() {
    sum_esp = 0;
    fore(i, 8) sum_esp += esp[i];
    worst_extra = sum_esp;

    ll sw_loose = (ll)c_sw * 7 / 10;
    ll sw_tight = (ll)c_sw;

    for (int t = 1; t <= 7; t++) {
        suf8[t][len[t]] = 0;
        foree(p, len[t]) suf8[t][p] = suf8[t][p + 1] + (rutas[t][p] == 8);

        ll ac1 = 0, ac2 = 0;
        foree(p, len[t]) {
            ac1 += c_base[rutas[t][p]][1];
            ac2 += c_base[rutas[t][p]][1];
            if (p + 1 < len[t]) {
                ac1 += sw_loose;
                ac2 += sw_tight;
            }
            min_rem_loose[t][p] = ac1;
            min_rem_tight[t][p] = ac2;
        }
    }
}

inline void clr() {
    fore(i, MAX_NODES) { q[i].clear(); hopq[i].clear(); fut[i].clear(); }
    pool_ptr = 0; proc = 0; acep = 0; t_act = 1;
    fore(i, n_cores + 1) fin_core[i] = 0;

    obs_sum_extra = 0;
    obs_cnt_extra = 0;
    est_mask_extra = clamp_ll((ll)(sum_esp / 8) * 3, 0, worst_extra);

    g_scan_all = false;
    g_force_flush = false;
    g_urgent_mode = false;
    g_last_arrive = 0;
}

inline void activate_node(int n) {
    while (!fut[n].empty()) {
        Paq* p = fut[n].top();
        if (p->disp > t_act) break;
        fut[n].pop();
        ll s = slack_now(p);
        if (s < t_act) hopq[n].push(p);
        else q[n].push(p);
    }
}

inline void clean_node(int n) {
    while (!q[n].empty()) {
        Paq* p = q[n].top();
        ll s = slack_now(p);
        if (s < t_act) { q[n].pop(); hopq[n].push(p); continue; }
        ll min_d = c_base[n][1];
        if (n == 8) min_d += (p->has_q ? p->mask_extra : (int)est_mask_extra);
        if (s < t_act + min_d) { q[n].pop(); hopq[n].push(p); continue; }
        break;
    }
}

inline void query_packet_if_needed(Paq* p) {
    if (!p) return;
    if (p->has_q) return;
    if (!p->ready_for_q) return; // should be true if currently waiting for node 8
    cout << "Q " << t_act << " " << p->id << "\n";
    cout.flush();
    int m; cin >> m;
    if (m == -1) exit(0);
    p->mask = m;
    p->has_q = true;
    p->mask_extra = mask_extra_calc(m);
    update_est_extra(p->mask_extra);
    recalc(p);
}

inline void prefetch_node8(int mx) {
    activate_node(8); clean_node(8);
    fore(rep, mx) {
        if (q[8].empty()) break;
        vector<Paq*> buf; buf.reserve(16);
        Paq* target = NULL; int tries = 14;
        while (tries-- && !q[8].empty()) {
            Paq* p = q[8].top(); q[8].pop();
            if (!p->has_q && p->ready_for_q) { target = p; break; }
            buf.pb(p);
        }
        for (Paq* p : buf) q[8].push(p);
        if (!target) break;
        query_packet_if_needed(target);
        ll s = slack_now(target);
        if (s < t_act) hopq[8].push(target);
        else q[8].push(target);
        activate_node(8); clean_node(8);
    }
}

struct Choice {
    bool ok = false;
    int node = 0, core = 0, k = 0;
    ll anchor = 0, late = 0, dur = 0;
    int aff = 0, home = 0;
    double eff = 0.0;
};

inline bool better_hop(const Choice& a, const Choice& b) {
    if (!b.ok) return true;
    if (a.eff != b.eff) return a.eff > b.eff;
    if (a.k != b.k) return a.k > b.k;
    if (a.aff != b.aff) return a.aff > b.aff;
    if (a.home != b.home) return a.home > b.home;
    return a.dur < b.dur;
}

inline bool better_feas(const Choice& a, const Choice& b) {
    if (!b.ok) return true;
    if (a.anchor != b.anchor) return a.anchor < b.anchor;
    bool al0 = (a.late == 0), bl0 = (b.late == 0);
    if (al0 && bl0) {
        if (a.eff != b.eff) return a.eff > b.eff;
        if (a.k != b.k) return a.k > b.k;
        if (a.aff != b.aff) return a.aff > b.aff;
        if (a.home != b.home) return a.home > b.home;
        return a.dur < b.dur;
    }
    if (al0 != bl0) return al0;
    if (a.late != b.late) return a.late < b.late;
    if (a.eff != b.eff) return a.eff > b.eff;
    if (a.k != b.k) return a.k > b.k;
    if (a.aff != b.aff) return a.aff > b.aff;
    if (a.home != b.home) return a.home > b.home;
    return a.dur < b.dur;
}

inline int compute_must(int n, Paq** cand, int cand_cnt, int maxk) {
    if (cand_cnt <= 0) return 0;
    ll anchor = slack_now(cand[0]);
    ll slack_to = anchor - t_act;
    ll margin = (ll)c_base[n][1] + (ll)c_sw;
    if (n == 8) margin += est_mask_extra;
    if (slack_to < 2500) margin = (ll)c_base[n][1];
    int must = 1;
    while (must < maxk && must < cand_cnt && slack_now(cand[must]) <= anchor + margin) must++;
    return must;
}

inline int build_order(Paq** cand, int must, int cand_cnt, int core) {
    int ord = 0;
    for (int i = must; i < cand_cnt; i++) if (cand[i]->ult_core == core) ord_idx[ord++] = i;
    for (int i = must; i < cand_cnt; i++) if (cand[i]->ult_core != core && cand[i]->home_core == core) ord_idx[ord++] = i;
    for (int i = must; i < cand_cnt; i++) if (cand[i]->ult_core != core && cand[i]->home_core != core) ord_idx[ord++] = i;
    return ord;
}

Choice eval_feas(int n, Paq** cand, int cand_cnt, int core) {
    Choice best; best.ok = false;
    int maxk = min(cap[n], cand_cnt); if (maxk <= 0) return best;

    ll anchor = slack_now(cand[0]);
    ll slack_to = anchor - t_act;

    int KCAP = min(maxk, 48);
    if (slack_to > 8000) KCAP = min(maxk, 96);
    else if (slack_to > 4000) KCAP = min(maxk, 72);

    int must = compute_must(n, cand, cand_cnt, KCAP);
    int ord_cnt = build_order(cand, must, cand_cnt, core);

    int aff = 0, home = 0, unk = 0, fresh = 0;
    ll ext_known = 0;
    for (int i = 0; i < must; i++) {
        Paq* p = cand[i];
        if (p->ult_core == core) aff++;
        if (p->home_core == core) home++;
        if (p->ult_core == -1) fresh++;
        if (n == 8) { if (p->has_q) ext_known += p->mask_extra; else unk++; }
    }

    ll unk_cost = worst_extra;
    if (n == 8 && slack_to > 3000) unk_cost = min(worst_extra, (est_mask_extra * 3) / 2);

    int cur_aff = aff, cur_home = home, cur_unk = unk, cur_fresh = fresh;
    ll cur_ext = ext_known;

    for (int add = 0; add <= ord_cnt; add++) {
        int k = must + add;
        if (k <= 0) continue;
        if (k > KCAP) break;

        // FIX 1 propagated: switches = selected - on_core - fresh
        int sw = k - cur_aff - cur_fresh;
        if (sw < 0) sw = 0;

        ll dur = c_base[n][k] + (ll)sw * (ll)c_sw + cur_ext;
        if (n == 8) dur += (ll)cur_unk * unk_cost;

        ll finish = t_act + dur;
        ll late = (finish > anchor ? finish - anchor : 0);

        Choice cur;
        cur.ok = true; cur.node = n; cur.core = core; cur.k = k;
        cur.anchor = anchor; cur.late = late; cur.dur = dur;
        cur.aff = cur_aff; cur.home = cur_home;
        cur.eff = (dur > 0 ? (double)k * (double)k / (double)dur : 0.0);

        if (better_feas(cur, best)) best = cur;

        if (add == ord_cnt) break;
        Paq* p = cand[ord_idx[add]];
        if (p->ult_core == core) cur_aff++;
        if (p->home_core == core) cur_home++;
        if (p->ult_core == -1) cur_fresh++;
        if (n == 8) { if (p->has_q) cur_ext += p->mask_extra; else cur_unk++; }
    }

    return best;
}

Choice eval_hop(int n, Paq** cand, int cand_cnt, int core) {
    Choice best; best.ok = false;
    int maxk = min(cap[n], cand_cnt); if (maxk <= 0) return best;

    int KCAP = min(maxk, 64);
    vector<int> ks; ks.reserve(10);
    for (int v = 1; v <= 32; v <<= 1) if (v <= KCAP) ks.pb(v);
    if (ks.empty() || ks.back() != KCAP) ks.pb(KCAP);

    int must = 1; if (must > KCAP) must = KCAP;
    int ord_cnt = build_order(cand, must, cand_cnt, core);

    for (int k : ks) {
        if (k < must) continue;
        int need = k - must;

        int aff = 0, home = 0, unk = 0, fresh = 0;
        ll ext_known = 0;
        for (int i = 0; i < must; i++) {
            Paq* p = cand[i];
            if (p->ult_core == core) aff++;
            if (p->home_core == core) home++;
            if (p->ult_core == -1) fresh++;
            if (n == 8) { if (p->has_q) ext_known += p->mask_extra; else unk++; }
        }
        for (int i = 0; i < need && i < ord_cnt; i++) {
            Paq* p = cand[ord_idx[i]];
            if (p->ult_core == core) aff++;
            if (p->home_core == core) home++;
            if (p->ult_core == -1) fresh++;
            if (n == 8) { if (p->has_q) ext_known += p->mask_extra; else unk++; }
        }

        int sw = k - aff - fresh;
        if (sw < 0) sw = 0;

        ll dur = c_base[n][k] + (ll)sw * (ll)c_sw + ext_known;
        if (n == 8) {
            ll avg_bit = sum_esp / 8;
            ll unk_est = (ll)avg_bit * 3;
            dur += (ll)unk * unk_est;
        }

        double eff = (dur > 0 ? (double)k * (double)k / (double)dur : 0.0);

        Choice cur;
        cur.ok = true; cur.node = n; cur.core = core; cur.k = k;
        cur.anchor = 0; cur.late = 0; cur.dur = dur;
        cur.aff = aff; cur.home = home; cur.eff = eff;

        if (better_hop(cur, best)) best = cur;
    }
    return best;
}

Choice find_best(bool hop_mode) {
    static pair<ll,int> nodes_buf[64];
    int nodes_cnt = 0;

    if (!hop_mode) {
        for (int n = 1; n <= 20; n++) if (!q[n].empty()) {
            ll s = slack_now(q[n].top());
            nodes_buf[nodes_cnt++] = {s, n};
        }
        sort(nodes_buf, nodes_buf + nodes_cnt);
        nodes_cnt = min(nodes_cnt, 14);
    } else {
        for (int n = 1; n <= 20; n++) if (!hopq[n].empty()) {
            nodes_buf[nodes_cnt++] = {-(ll)hopq[n].size(), n};
        }
        sort(nodes_buf, nodes_buf + nodes_cnt);
        nodes_cnt = min(nodes_cnt, 14);

        if (g_force_flush) {
            static pair<ll,int> extra[32];
            int ec = 0;
            for (int n = 1; n <= 20; n++) if (!q[n].empty()) extra[ec++] = {-(ll)q[n].size(), n};
            sort(extra, extra + ec);
            for (int i = 0; i < ec && nodes_cnt < 18; i++) {
                int nn = extra[i].second;
                bool ok = true;
                for (int j = 0; j < nodes_cnt; j++) if (nodes_buf[j].second == nn) { ok = false; break; }
                if (ok) nodes_buf[nodes_cnt++] = {extra[i].first, nn};
            }
        }
    }

    Choice best; best.ok = false;

    for (int it = 0; it < nodes_cnt; it++) {
        int n = nodes_buf[it].second;
        int cand_cnt = 0;

        int peek = 64;
        if (!hop_mode) {
            ll slack_to = slack_now(q[n].top()) - t_act;
            if (slack_to > 20000) peek = min(128, q[n].size());
            else if (slack_to > 8000) peek = min(96, q[n].size());
            else if (slack_to > 4000) peek = min(72, q[n].size());
            else peek = min(48, q[n].size());

            fore(i, peek) { candidate_buf[cand_cnt++] = q[n].top(); q[n].pop(); }
            for (int i = 0; i < cand_cnt; i++) q[n].push(candidate_buf[i]);
        } else {
            peek = min(128, hopq[n].size());
            fore(i, peek) { candidate_buf[cand_cnt++] = hopq[n].top(); hopq[n].pop(); }
            for (int i = 0; i < cand_cnt; i++) hopq[n].push(candidate_buf[i]);
        }
        if (cand_cnt == 0) continue;

        interesting_cores.clear();
        int take_tmp = min(cand_cnt, cap[n]);
        fore(i, take_tmp) {
            Paq* p = candidate_buf[i];
            if (p->ult_core != -1) add_unique_vec(interesting_cores, p->ult_core);
            add_unique_vec(interesting_cores, p->home_core);
        }

        check_list.clear();
        for (int ic : interesting_cores) if (ic >= 1 && ic <= n_cores && is_free[ic]) check_list.pb(ic);

        if (g_scan_all) {
            if (n_cores <= 16) {
                for (int fc : free_cores_list) add_unique_vec(check_list, fc);
            } else {
                int add = 0;
                for (int fc : free_cores_list) {
                    add_unique_vec(check_list, fc);
                    if (++add >= 16) break;
                }
            }
        } else {
            int added = 0;
            for (int i = sz(free_cores_list) - 1; i >= 0 && added < 6; i--) {
                int before = sz(check_list);
                add_unique_vec(check_list, free_cores_list[i]);
                if (sz(check_list) != before) added++;
            }
        }

        for (int core_id : check_list) {
            Choice cur = hop_mode ? eval_hop(n, candidate_buf, cand_cnt, core_id)
                                  : eval_feas(n, candidate_buf, cand_cnt, core_id);
            if (!cur.ok) continue;
            if (!hop_mode) { if (better_feas(cur, best)) best = cur; }
            else { if (better_hop(cur, best)) best = cur; }
        }
    }
    return best;
}

void execute_choice(const Choice& ch, bool hop_mode) {
    int best_node = ch.node, best_core = ch.core, want = ch.k;
    if (want <= 0) return;

    rejected_buf.clear(); final_batch.clear(); out_ids.clear();

    int heap_sz = !hop_mode ? (int)q[best_node].size() : (int)hopq[best_node].size();
    int safe_limit = max(want * 8, 96);
    safe_limit = min(safe_limit, heap_sz);

    int cand_cnt = 0;
    while (safe_limit-- > 0) {
        Paq* p = NULL;
        if (!hop_mode) {
            if (q[best_node].empty()) break;
            p = q[best_node].top(); q[best_node].pop();
            ll s = slack_now(p);
            if (s < t_act) { hopq[best_node].push(p); continue; }
        } else {
            if (hopq[best_node].empty()) break;
            p = hopq[best_node].top(); hopq[best_node].pop();
        }
        candidate_buf[cand_cnt++] = p;
        if (cand_cnt >= 900) break;
    }
    if (cand_cnt == 0) return;

    int maxk = min(cap[best_node], cand_cnt);
    if (want > maxk) want = maxk;

    int must = hop_mode ? 1 : compute_must(best_node, candidate_buf, cand_cnt, want);
    must = max(1, min(must, want));

    int ord_cnt = build_order(candidate_buf, must, cand_cnt, best_core);

    // --- Node 8 improvement: query some top candidates so we can pick cheaper extras
    if (best_node == 8) {
        int scan = min(cand_cnt, max(64, want * 3));
        for (int i = 0; i < scan; i++) query_packet_if_needed(candidate_buf[i]);
    }

    static bool take[1024];
    for (int i = 0; i < cand_cnt; i++) take[i] = false;

    for (int i = 0; i < must; i++) take[i] = true;

    int need = want - must;

    if (best_node != 8) {
        // original priority order
        for (int i = 0; i < ord_cnt && need > 0; i++) {
            int idx = ord_idx[i];
            if (!take[idx]) { take[idx] = true; need--; }
        }
    } else {
        // Fill the rest with "cheapest" packets (extra + switch), after must-urgent
        vector<pair<ll,int>> cand2;
        cand2.reserve(cand_cnt);
        for (int i = must; i < cand_cnt; i++) {
            if (take[i]) continue;
            Paq* p = candidate_buf[i];
            ll extra = (p->has_q ? (ll)p->mask_extra : est_mask_extra);
            ll swpen = is_switch(p, best_core) ? (ll)c_sw : 0LL;
            ll cost = extra + swpen;
            cand2.pb({cost, i});
        }
        if (need > 0 && !cand2.empty()) {
            int takeN = min(need, (int)cand2.size());
            nth_element(cand2.begin(), cand2.begin() + takeN, cand2.end(),
                        [](auto &a, auto &b){ return a.first < b.first; });
            for (int i = 0; i < takeN; i++) take[cand2[i].second] = true;
        }
    }

    for (int i = 0; i < cand_cnt; i++) {
        Paq* p = candidate_buf[i];
        if (!take[i]) rejected_buf.pb(p);
        else {
            // FIX 2: ensure real node8 cost known for ALL packets we execute on node8
            if (best_node == 8) query_packet_if_needed(p);

            final_batch.pb(p);
            out_ids.pb(p->id);
        }
    }

    if (!hop_mode) for (auto p : rejected_buf) q[best_node].push(p);
    else for (auto p : rejected_buf) hopq[best_node].push(p);

    if (final_batch.empty()) return;

    cout << "E " << t_act << " " << best_core << " " << best_node << " " << (int)final_batch.size();
    for (int id : out_ids) cout << " " << id;
    cout << "\n";
    cout.flush();

    ll dur = c_base[best_node][(int)final_batch.size()];
    ll ext = 0;
    int tr = 0;

    for (auto p : final_batch) {
        if (is_switch(p, best_core)) tr++;
        if (best_node == 8) {
            // now always known (queried); but keep safe fallback
            if (p->has_q) ext += p->mask_extra;
            else ext += worst_extra;
        }
    }

    dur += (ll)tr * (ll)c_sw + ext;

    fin_core[best_core] = t_act + dur;
    is_free[best_core] = false;

    for (int i = 0; i < sz(free_cores_list); i++) {
        if (free_cores_list[i] == best_core) {
            free_cores_list[i] = free_cores_list.back();
            free_cores_list.pop_back();
            break;
        }
    }

    for (auto p : final_batch) {
        p->ult_core = best_core;
        p->paso++;
        p->disp = t_act + dur;
        if (p->paso >= len[p->tipo]) { proc++; continue; }
        int nxt = rutas[p->tipo][p->paso];
        p->ready_for_q = (nxt == 8);
        recalc(p);
        fut[nxt].push(p);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> len[1])) return 0;
    fore(j, len[1]) cin >> rutas[1][j];
    for (int i = 2; i <= 7; i++) {
        cin >> len[i];
        fore(j, len[i]) cin >> rutas[i][j];
    }

    for (int i = 1; i <= 20; i++) {
        cin >> cap[i];
        for (int j = 1; j <= cap[i]; j++) cin >> c_base[i][j];
    }

    fore(i, 8) cin >> esp[i];
    cin >> n_cores >> c_sw >> c_r;

    pre();

    free_cores_list.reserve(MAX_CORES);
    rejected_buf.reserve(512);
    final_batch.reserve(512);
    out_ids.reserve(512);
    interesting_cores.reserve(MAX_CORES);
    check_list.reserve(MAX_CORES);

    fore(sub, 5) {
        if (!(cin >> N)) break;
        clr();

        while (proc < N) {
            bool progress = false;

            // Receive
            if (acep < N && fin_core[0] <= t_act) {
                cout << "R " << t_act << "\n";
                cout.flush();

                int k; cin >> k;
                if (k == -1) exit(0);

                fore(i, k) {
                    Paq* p = newPaq();
                    ll timeout_rel;
                    cin >> p->id >> p->t_lleg >> p->tipo >> timeout_rel;
                    p->limite = p->t_lleg + timeout_rel;
                    g_last_arrive = max(g_last_arrive, p->t_lleg);
                    p->paso = 0;
                    p->disp = t_act + c_r;
                    p->ult_core = -1;
                    p->mask = 0; p->has_q = false; p->mask_extra = 0;
                    p->home_core = 1 + (int)(((ll)p->id * 239017 + (ll)p->tipo * 10007) % (ll)n_cores);
                    int first = rutas[p->tipo][0];
                    p->ready_for_q = (first == 8);
                    recalc(p);
                    fut[first].push(p);
                }

                fin_core[0] = t_act + c_r;
                acep += k;
                progress = true;
            }

            for (int n = 1; n <= 20; n++) { activate_node(n); clean_node(n); }

            // Node 8 prefetch Q
            int mxQ = 2;
            activate_node(8); clean_node(8);
            if (!q[8].empty()) {
                ll slack8 = slack_now(q[8].top()) - t_act;
                int qs = q[8].size();
                if (slack8 <= URG_WIN) mxQ = 10;
                else if (qs > 220) mxQ = 7;
                else if (qs > 100) mxQ = 5;
                else mxQ = 3;
            }
            prefetch_node8(mxQ);

            // free cores
            free_cores_list.clear();
            fore(i, n_cores + 1) is_free[i] = false;
            for (int i = 1; i <= n_cores; i++) {
                if (fin_core[i] <= t_act) { free_cores_list.pb(i); is_free[i] = true; }
            }

            if (!free_cores_list.empty()) {
                ll total_feas = 0, total_hop = 0;
                ll earliest_slack = (ll)4e18;

                for (int n = 1; n <= 20; n++) {
                    total_feas += q[n].size();
                    total_hop += hopq[n].size();
                    if (!q[n].empty()) earliest_slack = min(earliest_slack, slack_now(q[n].top()));
                }

                bool panic = (t_act >= PANIC_T);
                bool urgent = (!panic && earliest_slack < (ll)4e18 && earliest_slack <= t_act + URG_WIN);
                bool has_hop = (total_hop > 0);
                bool has_feas = (total_feas > 0);

                bool overload = (total_hop > total_feas * 2 + 1200);
                bool doom = (total_hop > total_feas + 200);

                g_force_flush = (acep == N && !urgent && (t_act > g_last_arrive + 5000));
                g_urgent_mode = (urgent && !doom);
                g_scan_all = g_urgent_mode || overload || panic || (n_cores <= 16);

                if (g_force_flush) {
                    for (int n = 1; n <= 20; n++) {
                        int mv = min(32, (int)q[n].size());
                        while (mv-- > 0 && !q[n].empty()) {
                            Paq* p = q[n].top(); q[n].pop();
                            hopq[n].push(p);
                        }
                    }
                    has_hop = true;
                }

                int hop_quota = 0;
                if (has_hop) {
                    if (!g_urgent_mode || doom) {
                        hop_quota = 1;
                        if (total_hop > total_feas / 2) hop_quota = max(hop_quota, sz(free_cores_list) / 3);
                        if (total_hop > total_feas)     hop_quota = max(hop_quota, sz(free_cores_list) / 2);
                        if (overload)                   hop_quota = max(hop_quota, (int)sz(free_cores_list) * 2 / 3);
                        if (doom)                       hop_quota = max(hop_quota, (int)sz(free_cores_list) * 3 / 4);
                        if (g_force_flush)              hop_quota = max(hop_quota, (int)sz(free_cores_list) * 3 / 4);
                        hop_quota = min(hop_quota, sz(free_cores_list));
                        if (has_feas && !doom) hop_quota = min(hop_quota, max(0, sz(free_cores_list) - 1));
                    }
                }

                int hop_used = 0;

                while (!free_cores_list.empty()) {
                    bool hop_mode = false;
                    if (panic) hop_mode = true;
                    else {
                        if (!has_feas && has_hop) hop_mode = true;
                        else if (has_hop && hop_used < hop_quota) hop_mode = true;
                    }

                    Choice best = find_best(hop_mode);
                    if (!best.ok) {
                        if (!hop_mode && has_hop) { best = find_best(true); hop_mode = true; }
                        if (!best.ok) break;
                    }

                    execute_choice(best, hop_mode);
                    if (hop_mode) hop_used++;

                    progress = true;
                    for (int n = 1; n <= 20; n++) { activate_node(n); clean_node(n); }
                }
            }

            if (!progress) {
                ll jmp = (ll)4e18;
                if (acep < N && fin_core[0] > t_act) jmp = min(jmp, fin_core[0]);
                for (int i = 1; i <= n_cores; i++) if (fin_core[i] > t_act) jmp = min(jmp, fin_core[i]);
                for (int n = 1; n <= 20; n++) if (!fut[n].empty()) jmp = min(jmp, fut[n].top()->disp);
                if (jmp <= t_act) jmp = t_act + 1;
                t_act = (jmp != (ll)4e18) ? jmp : t_act + 1;
                if (t_act > T_LIMIT) t_act = T_LIMIT;
            }
        }

        cout << "F\n";
        cout.flush();
    }

    return 0;
}
