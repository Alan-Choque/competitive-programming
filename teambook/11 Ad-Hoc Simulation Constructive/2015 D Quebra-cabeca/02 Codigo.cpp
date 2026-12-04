#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int varId(const string& s) {
    return
        26 * (s[0] - 'a') +
        (s[1] - 'a');
}
string varName(int id) {
    string s(2, 'a');
    s[0] = char('a' + id / 26);
    s[1] = char('a' + id % 26);
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L, C;
    cin >> L >> C;
    const int VARS = 26 * 26;
    const int E = L + C;
    vector<vector<int>> coef(
        E,
        vector<int>(VARS, 0)
    );
    vector<ll> target(E, 0);
    vector<vector<int>> grid(
        L,
        vector<int>(C)
    );
    vector<char> used(VARS, 0);
    for (int r = 0; r < L; ++r) {
        for (int c = 0; c < C; ++c) {
            string name;
            cin >> name;
            int v = varId(name);
            grid[r][c] = v;
            used[v] = 1;
            ++coef[r][v];
            ++coef[L + c][v];
        }
        cin >> target[r];
    }
    for (int c = 0; c < C; ++c) {
        cin >> target[L + c];
    }
    vector<vector<pair<int,int>>> occurrences(VARS);
    vector<int> unknown(E, 0);
    for (int e = 0; e < E; ++e) {
        for (int v = 0; v < VARS; ++v) {
            if (coef[e][v] == 0) continue;
            ++unknown[e];
            occurrences[v].push_back({
                e,
                coef[e][v]
            });
        }
    }
    vector<ll> remaining = target;
    vector<char> known(VARS, 0);
    vector<ll> value(VARS, 0);
    queue<int> q;
    for (int e = 0; e < E; ++e) {
        if (unknown[e] == 1) {
            q.push(e);
        }
    }
    while (!q.empty()) {
        int e = q.front();
        q.pop();
        if (unknown[e] != 1) {
            continue;
        }
        int variable = -1;
        int multiplicity = 0;
        for (int v = 0; v < VARS; ++v) {
            if (
                coef[e][v] > 0 &&
                !known[v]
            ) {
                variable = v;
                multiplicity = coef[e][v];
                break;
            }
        }
        if (variable == -1) {
            continue;
        }
        ll v =
            remaining[e] /
            multiplicity;
        known[variable] = 1;
        value[variable] = v;
        for (auto [eq, count] : occurrences[variable]) {
            if (unknown[eq] == 0) {
                continue;
            }
            remaining[eq] -=
                1LL * count * v;
            --unknown[eq];
            if (unknown[eq] == 1) {
                q.push(eq);
            }
        }
    }
    for (int v = 0; v < VARS; ++v) {
        if (used[v]) {
            cout
                << varName(v)
                << ' '
                << value[v]
                << '\n';
        }
    }
}