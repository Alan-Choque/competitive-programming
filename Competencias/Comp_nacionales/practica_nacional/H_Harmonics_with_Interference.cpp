// #include<bits/stdc++.h>
// using namespace std;

// int main(){
//     ios_base::sync_with_stdio(false); cin.tie(0);cout.tie(0);
//     string M, N;
//     cin >> M >> N;
//     int m = M.size(), n = N.size();
//     reverse(M.begin(), M.end());
//     reverse(N.begin(), N.end());
    
// }
// #include <bits/stdc++.h>

// using namespace std;

// #define int long long int
// #define pi pair<int, int>
// #define pb push_back
// #define fir first
// #define sec second

// signed main()
// {
//   ios::sync_with_stdio(false);
//   cin.tie(0);
//   vector<string> s(2);
//   cin >> s[0] >> s[1];
//   vector<pi> aux;
//   for (int i = 0; i < 2; i++)
//   {
//     reverse(s[i].begin(), s[i].end());
//     for (int j = 0; j < s[i].size(); j++)
//     {
//       if (s[i][j] == '*')
//         aux.pb({i, j});
//     }
//   }
//   int x = aux.size();
//   for (int mask = 0; mask < (1 << x); mask++)
//   {
//     vector<string> v = s;
//     int cc = 0;
//     for (int i = 0; i < 2; i++)
//     {
//       for (int j = 0; j < v[i].size(); j++)
//       {
//         if (v[i][j] == '*')
//         {
//           char curr = (mask & (1 << cc)) ? '1' : '0';
//           v[i][j] = curr;
//           cc++;
//         }
//       }
//     }
//     int num = 0;
//     for (int j = 0; j < v[1].size(); j++)
//     {
//       if (v[1][j] == '1')
//         num |= (1 << j);
//     }
//     if (num == 0)
//     {
//       continue;
//     }
//     int pot = 1, x = 0;
//     for (int j = 0; j < v[0].size(); j++)
//     {
//       if (v[0][j] == '1')
//         x = (x + pot) % num;
//       pot = (pot * 2) % num;
//     }
//     if (x == 0)
//     {
//       reverse(v[0].begin(), v[0].end());
//       cout << v[0] << endl;
//       exit(0);
//     }
//   }
//   return 0;
// }
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    string M, N;
    cin >> M >> N;
    vector<int> starM, starN;
    for (int j = M.size() - 1; j >= 0; --j) if (M[j] == '*') starM.push_back(j);
    for (int j = N.size() - 1; j >= 0; --j) if (N[j] == '*') starN.push_back(j);
    int kM = (int)starM.size(), kN = (int)starN.size();
    vector<int> mapM(M.size(), -1), mapN(N.size(), -1);
    for (int t = 0; t < kM; ++t) mapM[ starM[t] ] = t;
    for (int t = 0; t < kN; ++t) mapN[ starN[t] ] = t;
    for (int maskN = 0; maskN < (1 << kN); ++maskN) {
        unsigned long long num = 0ULL;
        for (int idx = 0; idx < (int)N.size(); ++idx) {
            int bit;
            if (N[idx] == '*') {
                int t = mapN[idx];
                bit = (maskN >> t) & 1;
            } else {
                bit = (N[idx] == '1');
            }
            num = (num << 1) | (unsigned long long)bit;
        }
        if (num == 0ULL) continue;
        unsigned long long base = 0ULL;
        unsigned long long pow2 = 1ULL % num;
        vector<unsigned long long> contrib(kM, 0ULL);
        for (int j = (int)M.size() - 1; j >= 0; --j) {
            char c = M[j];
            if (c == '1') {
                base += pow2;
                if (base >= num) base %= num;
            } else if (c == '*') {
                int t = mapM[j];
                contrib[t] = pow2;
            }
            pow2 <<= 1;
            if (pow2 >= num) pow2 %= num;
        }
        base %= num;
        for (int maskM = 0; maskM < (1 << kM); ++maskM) {
            unsigned long long val = base;
            for (int t = 0; t < kM; ++t) if ((maskM >> t) & 1) {
                val += contrib[t];
                if (val >= num) val %= num;
            }
            if ((val % num) == 0ULL) {
                string out = M;
                for (int t = 0; t < kM; ++t)
                    out[ starM[t] ] = ((maskM >> t) & 1) ? '1' : '0';
                cout << out << "\n";
                return 0;
            }
        }
    }
    return 0;
}
