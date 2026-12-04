#include <bits/stdc++.h>
using namespace std;

int LIM = 1000000;

void procesa(const string &s, const vector<int> &id, vector<long long> &res) {
    int L = (int)s.size();
    for (int i = 0; i < L; i++) {
        char c = s[i];
        if (c < '0' || c > '9') continue;
        long long num = 0;
        int pos = i;
        bool corta = false;
        while (pos < L && s[pos] >= '0' && s[pos] <= '9') {
            num = num * 10 + (s[pos] - '0');
            pos++;
            if (num > LIM) {
                corta = true;
                break;
            }
            if (pos - i > 1) {
                int v = (int)num;
                int idx = id[v];
                if (idx != -1) res[idx]++;
            }
        }
        if (corta) continue;
        long long prim = num;
        if (pos >= L || (s[pos] != '+' && s[pos] != '*')) continue;
        long long suma = 0, ter = prim;
        while (pos < L) {
            char op = s[pos];
            if (op != '+' && op != '*') break;
            pos++;
            if (pos >= L) break;
            if (s[pos] < '0' || s[pos] > '9') break;
            long long pre_suma = suma;
            long long pre_ter = ter;
            num = 0;
            int posd = pos;
            while (posd < L && s[posd] >= '0' && s[posd] <= '9') {
                num = num * 10 + (s[posd] - '0');
                if (num > LIM) {
                    corta = true;
                    break;
                }
                long long val;
                if (op == '+') {
                    val = pre_suma + pre_ter + num;
                } else {
                    if (pre_ter > LIM) {
                        val = (long long)LIM + 1;
                    } else {
                        val = pre_suma + pre_ter * num;
                    }
                }
                if (val > LIM) {
                    corta = true;
                    break;
                }
                int v = (int)val;
                int idx = id[v];
                if (idx != -1) res[idx]++;
                posd++;
            }
            if (corta) break;
            pos = posd;
            if (op == '+') {
                suma = pre_suma + pre_ter;
                ter = num;
            } else {
                long long prod = pre_ter * num;
                if (prod > LIM) {
                    corta = true;
                    break;
                }
                suma = pre_suma;
                ter = prod;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    vector<int> a(q);
    int maxa = 0;
    for (int i = 0; i < q; i++) {
        cin >> a[i];
        if (a[i] > maxa) maxa = a[i];
    }
    LIM = max(LIM, maxa);

    vector<int> id(LIM + 1, -1);
    for (int i = 0; i < q; i++) id[a[i]] = i;
    vector<long long> res(q, 0);

    vector<long long> cnt_dig(LIM + 1, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char c = g[i][j];
            if (c >= '1' && c <= '9') {
                int v = c - '0';
                if (v <= LIM) cnt_dig[v]++;
            }
        }
    }

    vector<string> lineas;

    for (int i = 0; i < n; i++) lineas.push_back(g[i]);

    for (int j = 0; j < m; j++) {
        string t;
        for (int i = 0; i < n; i++) t.push_back(g[i][j]);
        lineas.push_back(t);
    }

    for (int c = 0; c < m; c++) {
        string t;
        int i = 0, j = c;
        while (i < n && j < m) {
            t.push_back(g[i][j]);
            i++; j++;
        }
        lineas.push_back(t);
    }
    for (int r = 1; r < n; r++) {
        string t;
        int i = r, j = 0;
        while (i < n && j < m) {
            t.push_back(g[i][j]);
            i++; j++;
        }
        lineas.push_back(t);
    }

    for (int c = 0; c < m; c++) {
        string t;
        int i = 0, j = c;
        while (i < n && j >= 0) {
            t.push_back(g[i][j]);
            i++; j--;
        }
        lineas.push_back(t);
    }
    for (int r = 1; r < n; r++) {
        string t;
        int i = r, j = m - 1;
        while (i < n && j >= 0) {
            t.push_back(g[i][j]);
            i++; j--;
        }
        lineas.push_back(t);
    }

    for (string &s : lineas) {
        if (s.empty()) continue;
        procesa(s, id, res);
        reverse(s.begin(), s.end());
        procesa(s, id, res);
    }

    for (int v = 1; v <= 9; v++) {
        int idx = (v <= LIM ? id[v] : -1);
        if (idx != -1) res[idx] += cnt_dig[v];
    }

    for (int i = 0; i < q; i++) {
        cout << res[i] << "\n";
    }
    return 0;
}
