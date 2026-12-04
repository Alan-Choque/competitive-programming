#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    int pot = bit_floor((unsigned int)n);
    int res = 2*(n - pot);
    cout << res << endl;
    return 0;
}