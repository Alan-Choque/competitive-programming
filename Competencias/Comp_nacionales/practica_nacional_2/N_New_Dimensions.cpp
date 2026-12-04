#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    vector<int> v(n);
    for(int i = 0 ; i < n ; i++) cin >> v[i];
    long long mn = *min_element(v.begin(), v.end());
    long long mx = *max_element(v.begin(), v.end());
    cout << (long long)(((mx-mx)*(mx-mx) + (mx-mn)*(mx-mn) + (mn-mx)*(mn-mx)))/2 << endl;
    return 0;
}