#include <bits/stdc++.h>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, j, k;
        cin >> n >> j >> k;
        string s_base;
        if (n == 12) {
            s_base = "12";
        } else if (n == 123) {
            s_base = "123";
        } else {
            s_base = "1234";
        }
        vector<string> perms;
        string temp = s_base;
        do {
            perms.push_back(temp);
        } while (next_permutation(temp.begin(), temp.end()));
        string perm_j = perms[j - 1];
        string perm_k = perms[k - 1];
        int A = 0;
        int B = 0;
        vector<int> freq_j(10, 0);
        vector<int> freq_k(10, 0);
        for (int i = 0; i < (int)s_base.size(); i++) {
            if (perm_j[i] == perm_k[i]) {
                A++;
            } else {
                freq_j[perm_j[i] - '0']++;
                freq_k[perm_k[i] - '0']++;
            }
        }
        for (int i = 0; i <= 9; i++) {
            B += min(freq_j[i], freq_k[i]);
        }
        cout << A << "A" << B << "B" << endl;
    }
    return 0;
}