#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    vector<int> a, b;
    long long A = 0, B = 0;
    for ( int i = n; i >= 1; i--){
        if(A  > B){
            b.push_back(i);
            B += i;
        }else{
            a.push_back(i);
            A += i;
        }
    }
    if( A == B){
        cout << "YES" << "\n";
        cout << a.size() << "\n";
        for(int x : a){
            cout << x << " ";
        }
        cout << "\n";
        cout << b.size() << "\n";
        for(int x : b){
            cout << x << " ";
        }
    }else{
        cout << "NO" << "\n";
    }
    return 0;
}