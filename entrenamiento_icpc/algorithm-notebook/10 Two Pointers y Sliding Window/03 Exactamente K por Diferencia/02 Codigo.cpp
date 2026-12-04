#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll atMostKDistinct(const vector<int>& a, int k) {
    if (k < 0) return 0;
    unordered_map<int,int> freq;
    int l = 0;
    int distinct = 0;
    ll answer = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        if (freq[a[r]]++ == 0) {
            ++distinct;
        }
        while (distinct > k) {
            if (--freq[a[l]] == 0) {
                --distinct;
            }
            ++l;
        }
        answer += r - l + 1;
    }
    return answer;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    cout << atMostKDistinct(a, k)
          - atMostKDistinct(a, k - 1)
         << '\n';
    return 0;
}