#include<bits/stdc++.h>

using namespace std;
#define ll long long
int main(){
    int n;
    cin >> n;
    vector<ll> v(n);
    vector<ll> v2(n);
    int pos = 0;
    vector<int>nega;
    for(int i = 0 ; i < n; i++){
        cin >> v[i];
    }
    for(int i = 0; i < n; i++){
        cin >> v2[i];
    }
    v2 = {3, 2, 4};
    // sort(v.rbegin(), v.rend());
    // sort(v2.begin(), v2.end());
    ll res = 0;
    for(int i = 0; i <= n - 1; i++){
        for(int j = i; j <= n - 1; j++){
            for(int k = i; k <= j; k++){
                res += v[k] * v2[k];
            }
        }
    }
    cout << res << endl;
}