#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    long long n;
    cin >> n;
    long long x = n;
    int c = 0;
    while(x>0){
        int dig;
        dig= x%10;
        x /= 10;
        if(dig == 0) continue;
        if(n % dig == 0){
            c++;
        }
    }
    cout << c << endl;
}