#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    vector<long long> w(n);
    for(long long &i : w){
        cin >> i;
    }
    vector<double> p(n), q(n);
    for(double &i : p){
        cin >> i;
    }
    for(double &i : q){
        cin >> i;
    }
    vector<double> dp(3, (double)w[n-1]);
    for(int i = n - 1; i >= 0; i--){
        vector<double> sig(3);
        double dinSeguro = (i == 0 ? 0.0 : w[i - 1]);
        for(int e = 0; e < 3; e++){
            double mejor = max(dinSeguro, p[i] * dp[e]);
            if(e > 0){
                mejor = max(mejor, q[i] * dp[e - 1]);
            }
            sig[e] = mejor;
        }
        dp = sig;
    }
    cout << fixed << setprecision(10) << dp[2] << endl;
    return 0;
}