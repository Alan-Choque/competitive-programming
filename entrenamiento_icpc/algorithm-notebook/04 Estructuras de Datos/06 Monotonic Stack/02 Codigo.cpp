#include <bits/stdc++.h>
using namespace std;
// Siguiente elemento estrictamente mayor a la derecha.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    vector<int> nextGreater(n, -1);
    vector<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && a[st.back()] < a[i]) {
            nextGreater[st.back()] = i;
            st.pop_back();
        }
        st.push_back(i);
    }
    for (int x : nextGreater) {
        cout << (x == -1 ? -1 : x + 1) << ' ';
    }
    cout << '\n';
    return 0;
}