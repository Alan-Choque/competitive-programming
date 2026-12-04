#include <bits/stdc++.h>
using namespace std;
using ld = long double;
const ld PI = acosl(-1.0L);
const ld TWO_PI = 2.0L * PI;
struct Event {
    ld angle;
    long long dA;
    long long dB;
    bool operator<(const Event& o) const {
        return angle < o.angle;
    }
};
ld normAngle(ld x) {
    x = fmodl(x, TWO_PI);
    if (x < 0) {
        x += TWO_PI;
    }
    return x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> X(N), Y(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i] >> Y[i];
    }
    vector<Event> events;
    events.reserve(2 * N);
    long long sumA = 0;
    long long sumB = 0;
    for (int i = 0; i < N; ++i) {
        int j = (i + 1) % N;
        long long dx = X[j] - X[i];
        long long dy = Y[j] - Y[i];
        long long A = dx;
        long long B = -dy;
        ld phi = atan2l((ld)B, (ld)A);
        ld start = normAngle(phi - PI / 2);
        ld finish = normAngle(phi + PI / 2);
        // Active on the open circular interval (start, finish).
        events.push_back({start, +A, +B});
        events.push_back({finish, -A, -B});
        // Active immediately to the left of angle 0.
        // We will process events starting at angle 0, so the sweep
        // state must represent 0^- rather than 0^+.
        if (
            A > 0 ||
            (A == 0 && B < 0)
        ) {
            sumA += A;
            sumB += B;
        }
    }
    sort(events.begin(), events.end());
    ld answer = numeric_limits<ld>::infinity();
    auto evaluate = [&](ld angle) -> ld {
        ld value =
            (ld)sumA * cosl(angle) +
            (ld)sumB * sinl(angle);
        if (value < 0 && value > -1e-10L) {
            value = 0;
        }
        return value;
    };
    // Angle 0 is harmless to evaluate too.
    answer = min(answer, evaluate(0));
    const ld EPS = 1e-15L;
    for (int i = 0; i < (int)events.size(); ) {
        int j = i + 1;
        while (
            j < (int)events.size() &&
            fabsl(events[j].angle - events[i].angle) <= EPS
        ) {
            ++j;
        }
        ld theta = events[i].angle;
        // Event terms themselves are zero here, so evaluating before
        // or after applying the group gives the same physical value.
        answer = min(answer, evaluate(theta));
        for (int k = i; k < j; ++k) {
            sumA += events[k].dA;
            sumB += events[k].dB;
        }
        answer = min(answer, evaluate(theta));
        i = j;
    }
    if (answer < 0) answer = 0;
    cout << fixed << setprecision(2)
         << (double)(answer + 1e-12L)
         << '\n';
}