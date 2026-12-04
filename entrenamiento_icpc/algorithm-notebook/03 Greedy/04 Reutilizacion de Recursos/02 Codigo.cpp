#include <bits/stdc++.h>
using namespace std;
// Patron tipo "flechas":
// si existe un recurso en estado h, usarlo;
// despues pasa al estado h-1.
// Si no existe, crear uno nuevo.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    unordered_map<int,int> cnt;
    long long created = 0;
    for (int i = 0; i < n; ++i) {
        int h;
        cin >> h;
        if (cnt[h] > 0) {
            --cnt[h];
        } else {
            ++created;
        }
        ++cnt[h - 1];
    }
    cout << created << '\n';
    return 0;
}