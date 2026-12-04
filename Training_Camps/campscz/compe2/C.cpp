#include <bits/stdc++.h>
using namespace std;

long long solve2(int r, int s, long long x, long long y){
    vector<pair<int,int>> pat;

    for(int p = 1; p <= 4; p++){
        for(int q = 1; q <= 4; q++){
            if((p * r + q * s) % 5 == 0 && p + q < 5){
                pat.push_back({p, q});
            }
        }
    }

    sort(pat.begin(), pat.end());
    pat.erase(unique(pat.begin(), pat.end()), pat.end());

    long long best = x / 5 + y / 5;

    if(pat.empty()) return best;

    if((int)pat.size() == 1){
        auto [p, q] = pat[0];
        long long lim = min(x / p, y / q);

        for(long long t = 0; t <= lim; t++){
            long long rx = x - 1LL * p * t;
            long long ry = y - 1LL * q * t;
            best = max(best, t + rx / 5 + ry / 5);
        }

        return best;
    }

    auto run = [&](pair<int,int> a, pair<int,int> b){
        long long ans = best;
        long long lim = min(x / a.first, y / a.second);

        for(long long t = 0; t <= lim; t++){
            long long rx = x - 1LL * a.first * t;
            long long ry = y - 1LL * a.second * t;

            long long mx = min(rx / b.first, ry / b.second);
            long long ini = max(0LL, mx - 10);

            for(long long u = ini; u <= mx; u++){
                long long nx = rx - 1LL * b.first * u;
                long long ny = ry - 1LL * b.second * u;
                ans = max(ans, t + u + nx / 5 + ny / 5);
            }
        }

        return ans;
    };

    best = max(best, run(pat[0], pat[1]));
    best = max(best, run(pat[1], pat[0]));

    return best;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> cnt(5, 0);

    for(int i = 0; i < n; i++){
        long long x;
        cin >> x;
        cnt[x % 5]++;
    }

    long long ans = cnt[0];

    long long p14 = min(cnt[1], cnt[4]);
    ans += p14;
    cnt[1] -= p14;
    cnt[4] -= p14;

    long long p23 = min(cnt[2], cnt[3]);
    ans += p23;
    cnt[2] -= p23;
    cnt[3] -= p23;

    vector<int> act;
    for(int i = 1; i < 5; i++){
        if(cnt[i] > 0) act.push_back(i);
    }

    if(act.size() == 1){
        ans += cnt[act[0]] / 5;
    }else if(act.size() == 2){
        ans += solve2(act[0], act[1], cnt[act[0]], cnt[act[1]]);
    }

    cout << ans << '\n';

    return 0;
}
