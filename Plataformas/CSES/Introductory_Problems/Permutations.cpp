#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    vector<int> v;
    if ( n == 4) v = {3, 1, 4 , 2};
    for(int i = 1 ; i <= n; i+=2) v.push_back(i);
    for(int i = 2 ; i <= n; i+=2) v.push_back(i);
    for(int i = 0; i < n - 1; i++){
        if(abs(v[i]  - v[i + 1]) == 1){
            cout << "NO SOLUTION" << endl;
            return 0;
        } 
    };
    for(int i = 0; i < n; i++) cout << v[i] << " ";
    return 0;
}