#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<long long> v(n);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        cin >> v[i];
        total += v[i];
    }

    sort(v.begin(), v.end());

    long long limite = total / 2 + 1;
    long long segundo = v[n - 2];

    if (n == 2) {
        cout << (segundo > v[n-1] ? "0" : "IMPOSSIBLE TO WIN") << "\n";
        return 0;
    }

    if (segundo >= limite) {
        cout << 0 << "\n";
        return 0;
    }

    vector<long long> eliminables(v.begin(), v.begin() + n - 2);
    sort(eliminables.rbegin(), eliminables.rend());

    int rondas = 0;
    for (int i = 0; i < (int)eliminables.size(); i++) {
        segundo += eliminables[i];
        rondas++;
        if (segundo >= limite) {
            cout << rondas << "\n";
            return 0;
        }
    }

    cout << "IMPOSSIBLE TO WIN\n";
    return 0;
}
