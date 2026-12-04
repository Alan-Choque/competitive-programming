#include <bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int h1, m1, h2, m2, total_minutes_diff;
    cin >> h1 >> m1 >> h2 >> m2;
    total_minutes_diff = (h2 * 60 + m2) - (h1 * 60 + m1);
    if (total_minutes_diff <= 0) {
        total_minutes_diff += 24 * 60;
    }

    cout << "O JOGO DUROU " << total_minutes_diff / 60 << " HORA(S) E "
        << total_minutes_diff % 60 << " MINUTO(S)" << endl;

    return 0;
}