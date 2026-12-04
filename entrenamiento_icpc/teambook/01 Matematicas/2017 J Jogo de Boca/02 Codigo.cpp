#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string n;
    cin >> n;
    int rem = 0;
    for (char c : n)
        rem = (rem * 10 + (c - '0')) % 3;
    cout << rem << '\n';
}