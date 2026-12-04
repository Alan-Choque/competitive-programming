#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);cout.tie(0);
    int n, k;
    cin >> n >> k;
    int res = (k - (n - 1)) / n;
    cout << (k - (n - 1)) / n << endl;
}