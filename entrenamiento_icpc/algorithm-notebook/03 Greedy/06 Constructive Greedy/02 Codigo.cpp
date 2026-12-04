#include <bits/stdc++.h>
using namespace std;
// Ejemplo generico:
// construir una cadena sin dos caracteres iguales consecutivos
// a partir de frecuencias.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    priority_queue<pair<int,char>> pq;
    for (int i = 0; i < k; ++i) {
        char c;
        int cnt;
        cin >> c >> cnt;
        if (cnt > 0) {
            pq.push({cnt, c});
        }
    }
    string ans;
    pair<int,char> blocked = {0, 0};
    while (!pq.empty()) {
        auto [cnt, c] = pq.top();
        pq.pop();
        ans.push_back(c);
        --cnt;
        if (blocked.first > 0) {
            pq.push(blocked);
        }
        blocked = {cnt, c};
    }
    if (blocked.first > 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    cout << ans << '\n';
    return 0;
}