//Codigo de Alan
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

struct Paq {
    int id, tipo;
    ll t_lleg, limite, disp, est;
    int paso, ult_core, mask;
};

int rutas[8][55], len[8], cap[25], c_base[25][155], esp[8];
int n_cores, c_sw, c_r, N, proc, acep;
ll t_act, fin_core[55], min_rem[8][55];
deque<Paq*> q[25];
map<int, Paq*> m_paq;

void pre() {
    for(int t = 1; t <= 7; t++) {
        ll ac = 0;
        for(int p = len[t] - 1; p >= 0; p--) {
            ac += c_base[rutas[t][p]][1];
            min_rem[t][p] = ac;
        }
    }
}

void clr() {
    fore(i, 21) {
        for(auto p : q[i]) delete p;
        q[i].clear();
    }
    m_paq.clear();
    proc = 0; acep = 0; t_act = 1;
    fore(i, n_cores + 1) fin_core[i] = 0;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if(!(cin >> len[1])) return 0;
    fore(j, len[1]) cin >> rutas[1][j];
    for(int i = 2; i <= 7; i++) {
        cin >> len[i];
        fore(j, len[i]) cin >> rutas[i][j];
    }
    for(int i = 1; i <= 20; i++) {
        cin >> cap[i];
        for(int j = 1; j <= cap[i]; j++) cin >> c_base[i][j];
    }
    fore(i, 8) cin >> esp[i];
    cin >> n_cores >> c_sw >> c_r;

    pre();

    fore(sub, 5) {
        if(!(cin >> N)) break;
        clr();

        while(proc < N) {
            bool ok = false;

            if(acep < N && fin_core[0] <= t_act) {
                cout << "R " << t_act << endl;
                int k; cin >> k;
                if(k == -1) exit(0);
                fore(i, k) {
                    Paq* p = new Paq();
                    cin >> p->id >> p->t_lleg >> p->tipo >> p->limite;
                    p->paso = 0;
                    p->disp = t_act + c_r + 1;
                    p->ult_core = -1;
                    p->mask = 0;
                    p->est = min_rem[p->tipo][0];
                    m_paq[p->id] = p;
                    q[rutas[p->tipo][0]].pb(p);
                }
                fin_core[0] = t_act + c_r; 
                acep += k;
                ok = true;
            }

            if(!q[8].empty()) {
                Paq* p = q[8].front();
                if(p->disp <= t_act && p->mask == 0) {
                    cout << "Q " << t_act << " " << p->id << endl;
                    int m; cin >> m;
                    if(m == -1) exit(0);
                    p->mask = (m == 0 ? -1 : m);
                    if(p->mask != -1) 
                        fore(b, 8) if((p->mask >> b) & 1) p->est += esp[b];
                    ok = true;
                }
            }

            for(int i = 1; i <= n_cores; i++) {
                if(fin_core[i] >= t_act) continue; 
                int b_nod = -1;
                double mx_sc = -1e18;
                
                for(int n = 1; n <= 20; n++) {
                    if(q[n].empty()) continue;
                    int cnt = 0, aff = 0, lmt = cap[n], scn = 0;
                    ll mn_slk = 2e18;

                    for(auto p : q[n]) {
                        if(scn++ > lmt * 2) break; 
                        if(p->disp > t_act || (n == 8 && p->mask == 0)) continue;

                        cnt++;
                        if(p->ult_core == i) aff++;
                        ll slk = p->limite - (t_act + min_rem[p->tipo][p->paso]);
                        if(slk < mn_slk) mn_slk = slk;
                        if(cnt >= lmt) break;
                    }
                    if(!cnt) continue;

                    double sc = 0, rat = (double)cnt / lmt;
                    sc -= mn_slk * 5.0; 
                    sc += aff * c_sw * 120.0;
                    sc += rat * 3000.0;
                    if(rat < 0.2 && mn_slk > 5000) sc -= 15000.0;

                    if(sc > mx_sc) { mx_sc = sc; b_nod = n; }
                }

                if(b_nod != -1 && mx_sc > -10000.0) {
                    vector<Paq*> l; vi ids;
                    int mx = cap[b_nod];
                    deque<Paq*> rem;
                    
                    while(!q[b_nod].empty()) {
                        Paq* p = q[b_nod].front(); q[b_nod].pop_front();
                        bool tk = false;
                        if(l.size() < mx && p->disp <= t_act) {
                            if(!(b_nod == 8 && p->mask == 0)) {
                                l.pb(p); ids.pb(p->id); tk = true;
                            }
                        }
                        if(!tk) rem.pb(p);
                    }
                    foree(z, rem.size()) q[b_nod].push_front(rem[z]);
                    if(l.empty()) continue;

                    ll dur = c_base[b_nod][l.size()], ext = 0;
                    int tr = 0;
                    for(auto p : l) {
                        if(p->ult_core != -1 && p->ult_core != i) tr++;
                        if(p->ult_core == -1) tr++; 
                        if(b_nod == 8 && p->mask != -1) 
                            fore(b, 8) if((p->mask >> b) & 1) ext += esp[b];
                    }
                    dur += (ll)tr * c_sw + ext;

                    cout << "E " << t_act << " " << i << " " << b_nod << " " << l.size();
                    for(int id : ids) cout << " " << id;
                    cout << endl;

                    fin_core[i] = t_act + dur;
                    for(auto p : l) {
                        p->ult_core = i; p->paso++; p->disp = t_act + dur + 1;
                        if(p->paso >= len[p->tipo]) proc++;
                        else q[rutas[p->tipo][p->paso]].pb(p);
                    }
                    ok = true;
                }
            }

            if(!ok) {
                ll jmp = 4e18; 
                if(acep < N) {
                    if(fin_core[0] >= t_act && fin_core[0] < jmp) jmp = fin_core[0];
                    else if(fin_core[0] < t_act) jmp = t_act;
                }
                for(int i = 1; i <= n_cores; i++) 
                    if(fin_core[i] >= t_act) jmp = min(jmp, fin_core[i] + 1);
                
                for(int n = 1; n <= 20; n++) 
                    if(!q[n].empty()) {
                        ll d = q[n].front()->disp;
                        if(d > t_act) jmp = min(jmp, d);
                    }

                if(jmp > t_act && jmp != 4e18) t_act = jmp;
                else t_act++;
            }
        }
        cout << "F" << endl;
    }
    return 0;
}