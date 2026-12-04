#include <bits/stdc++.h>
using namespace std;


pair<long long,long long> fibo(long long n){
    if(n == 0) return {0,1};
    auto [a,b] = fibo(n>>1);
    long long c = a * (2*b - a);
    long long d = a*a + b*b;
    if(n & 1) return {d, c+d};
    else return {c, d};
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    cout << fibo(n + 1).first << endl;
}

