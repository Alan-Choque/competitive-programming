#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> pos(n + 1);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        pos[x] = i;
    }
    int blocos = 1;
    for (int x = 1; x < n; x++) {
        if (pos[x] > pos[x + 1]) blocos++;
    }
    int k = 0;
    int capacidade = 1;
    while (capacidade < blocos) {
        capacidade <<= 1;
        k++;
    }
    cout << k << '\n';
}