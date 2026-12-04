#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    long long n;
    cin >> n;
    long long a;
    long long suma = 0;
    for(int i = 0; i < n -1; i++){
        cin >> a;
        suma += a;
    }
    cout << (n*(n+1)/2) - suma << endl;
    return 0;
}