#include<bits/stdc++.h>

using namespace std;

int main(){
    int N, K;
    cin >> N >> K;
    vector<long long> a(N);
    vector<pair<long long, int>> ord;
    for(int i = 0; i < N; i++){
        cin >> a[i];
        ord.push_back({a[i], i + 1});
    }
    sort(ord.begin(), ord.end());
    vector<vector<int>> pos;
    for(int i = 0; i < N;){
        int j = i;
        vector<int> p;
        while(j < N && ord[j].first == ord[i].first){
            p.push_back(ord[j].second);
            j++;
        }
        pos.push_back(p);
        i = j;
    }
    auto ok = [&](long double r){
        long double n = r * K;
        for(auto p : pos){
            int l = 0;
            for(int j = 0; j < (int)p.size(); j++){
                while(p[j] - p[l] + 1 > K){
                    l++;
                }
                if((long double)(j - l + 1) + 1e-15 >= n){
                    return true;
                }
            }
            int s = 0;
            long double mejor = 1e100;
            for(int j = 0; j < (int)p.size(); j++){
                while(s <= j && p[s] <= p[j] - K + 1){
                    mejor = min(mejor, (long double)s - r * p[s]);
                    s++;
                }
                long double act = (long double)(j + 1) - r * (p[j] + 1);
                if(act + 1e-15 >= mejor){
                    return true;
                }
            }
        }
        return false;
    };
    long double lo = 0;
    long double hi = 1;
    for(int i = 0; i < 70; i++){
        long double mid = (lo + hi) / 2;
        if(ok(mid)){
            lo = mid;
        }else{
            hi = mid;
        }
    }
    cout << fixed << setprecision(12) << (double)lo << endl;
}
