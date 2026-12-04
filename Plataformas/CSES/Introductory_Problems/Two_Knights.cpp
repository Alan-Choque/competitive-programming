#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int max_n;
    cin >> max_n;
    for ( int n  = 1; n <= max_n; n++){
        long long size =  n * n;
        long long allWays = size * ( size - 1) / 2;
        long long badWays = 0;
        badWays += 8  * (n-4) * (n-4);
        badWays += 6 * (n - 4) * 4;
        badWays += 4 * (n - 3) * 4;
        badWays += 3 * 8;
        badWays += 2 * 4;
        badWays /=2;
        cout << allWays - badWays << endl;
    }
    return 0;
}