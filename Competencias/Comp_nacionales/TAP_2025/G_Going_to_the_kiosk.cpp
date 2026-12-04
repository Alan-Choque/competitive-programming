#include<bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int a, b, c;
    cin >> a >> b >> c;
    if((b - a) % c == 0){
        cout << 'S' << endl;
    }
    else{
        cout << 'N' << endl;
    }
}