#include <bits/stdc++.h>
using namespace std;
const int MAX_BITS = 31; //10^9
int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    vector<int> cnt(MAX_BITS, 0);
    for (int x : a) {
        for (int b = 0; b < MAX_BITS; b++) {
            if (x & (1 << b)) cnt[b]++;
        }
    }
    vector<int> lex(n, 0);
    for (int i = 0; i < n; i++) {
        for (int b = MAX_BITS - 1; b >= 0; b--) {
            if (cnt[b] > 0) {
                lex[i] |= (1 << b);
                cnt[b]--;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        cout << lex[i] << " ";
    }
    cout << "\n";
}
