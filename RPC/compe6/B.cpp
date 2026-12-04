#include <bits/stdc++.h>

using namespace std;

int main() {
    int n; cin >> n;
    double ans = -1.0;

    auto solve = [&]() -> void {
        double x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        if (x1 * x2 < 0) {
            double t = -x1 / (x2 - x1);
            double y = y1 + t * (y2 - y1);

            if(y > 0) {
                if (ans == -1.0 || y < ans) {
                    ans = y;
                }
            }

        }
    };

    while(n--) solve();

    cout << fixed << setprecision(10) << ans << '\n' ;

}
