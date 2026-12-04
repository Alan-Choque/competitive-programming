#include<bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, m, k;
    cin >> n >> m >>k;
    vector<ll> a(n), b(m);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    for(int i = 0; i < m; i++){
        cin >> b[i];
    }
    ll c = 0, i = 0, j = 0;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    while(i < n && j < m){
        if(b[j] < a[i] - k) j++;
        else if(b[j] > a[i] + k) i++;
        else{
            c++; i++; j++;
        }
    }
    cout << c << endl;
    
}
