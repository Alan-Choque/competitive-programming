#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    long long a = 1;
    long long b = 1;
    for (int i = 0; i < N; ++i) {
        long long na = b;
        long long nb = a + b;
        a = na;
        b = nb;
    }
    cout << a << '\n';
}