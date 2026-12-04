#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using u128 = __uint128_t;
ull C[51][51];
ull count_le(vector<ull> w, int K, ull W) {
    sort(w.begin(), w.end());
    int need = K;
    u128 rem = W;
    ull ans = 0;
    for (int i = (int)w.size() - 1; i >= 0; --i) {
        if (need == 0) break;
        if (i + 1 < need) break;
        if ((u128)w[i] > rem) continue;
        ans += C[i][need];
        rem -= w[i];
        --need;
    }
    if (need == 0) ++ans;
    return ans;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for(int n=0;n<=50;n++){
        C[n][0]=C[n][n]=1;
        for(int k=1;k<n;k++) C[n][k]=C[n-1][k-1]+C[n-1][k];
    }
    int N,K; cin>>N>>K;
    vector<ull>w(N); for(auto &x:w)cin>>x;
    ull A,B;cin>>A>>B;
    ull hi=count_le(w,K,B);
    ull lo=(A==0?0:count_le(w,K,A-1));
    cout<<hi-lo<<'\n';
}