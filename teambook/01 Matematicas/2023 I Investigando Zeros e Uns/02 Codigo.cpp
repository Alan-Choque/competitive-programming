#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long cnt[2] = {1, 0};
    long long ans = 0;
    int paridade = 0;
    for (int i = 0; i < n; i++) {
        int b;
        cin >> b;
        paridade ^= b;
        ans += cnt[paridade ^ 1];
        cnt[paridade]++;
    }
    cout << ans << '\n';
}