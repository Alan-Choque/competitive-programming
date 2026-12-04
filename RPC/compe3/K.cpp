#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

int W, D;

bool balanceOk(int a, int b, int c) {
    return abs(a-b) <= D && abs(a-c) <= D && abs(b-c) <= D;
}

map<tuple<int,int,int,int,int>, long long> memo;

long long dp(int pos, int last, int consec, int ca, int cb) {
    if (pos == W) {
        int cc = W - ca - cb;
        return balanceOk(ca, cb, cc) ? 1 : 0;
    }
    auto key = make_tuple(pos, last, consec, ca, cb);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;

    long long res = 0;
    for (int ch = 0; ch < 3; ch++) {
        if (ch == last) {
            if (ch != 1) continue;
            if (consec >= 2) continue;
        }
        int nca = ca + (ch == 0);
        int ncb = cb + (ch == 1);
        int ncc = (pos + 1) - nca - ncb;
        int nconsec = (ch == last) ? consec + 1 : 1;
        int remaining = W - pos - 1;
        bool prunable = false;
        int counts[3] = {nca, ncb, ncc};
        for (int i = 0; i < 3 && !prunable; i++)
            for (int j = i+1; j < 3 && !prunable; j++)
                if (abs(counts[i]-counts[j]) > D + remaining)
                    prunable = true;
        if (prunable) continue;
        res += dp(pos + 1, ch, nconsec, nca, ncb);
    }
    memo[key] = res;
    return res;
}

long long palindromes_count = 0;
int seq[52];

bool checkRule1(int pos) {
    if (pos == 0) return true;
    int prev = seq[pos-1], cur = seq[pos];
    if (cur == prev) {
        if (cur != 1) return false;
        if (pos >= 2 && seq[pos-2] == 1) return false;
    }
    return true;
}

void genPalindromes(int left, int right, int ca, int cb) {
    if (left > right) {
        int cc = W - ca - cb;
        if (balanceOk(ca, cb, cc)) palindromes_count++;
        return;
    }
    for (int ch = 0; ch < 3; ch++) {
        seq[left] = ch;
        seq[right] = ch;
        if (!checkRule1(left)) continue;
        if (right != left) {
            if (right > 0 && seq[right-1] == ch) {
                if (ch != 1) continue;
                if (right >= 2 && seq[right-2] == 1) continue;
            }
        }
        int nca = ca + (ch == 0) * (left == right ? 1 : 2);
        int ncb = cb + (ch == 1) * (left == right ? 1 : 2);
        int filled = (left + 1) + (W - right);
        int remaining = W - filled;
        int cc_now = filled - nca - ncb;
        bool prunable = false;
        int counts[3] = {nca, ncb, cc_now};
        for (int i = 0; i < 3 && !prunable; i++)
            for (int j = i+1; j < 3 && !prunable; j++)
                if (abs(counts[i]-counts[j]) > D + remaining)
                    prunable = true;
        if (prunable) continue;
        genPalindromes(left + 1, right - 1, nca, ncb);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> W >> D;

    long long total = dp(0, -1, 0, 0, 0);

    palindromes_count = 0;
    genPalindromes(0, W - 1, 0, 0);

    cout << total - palindromes_count << "\n";
    return 0;
}
