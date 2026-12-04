#include<bits/stdc++.h>
using namespace std;
int m;
bool comp (int a , int b){
    if(a%m == b%m){
        if(abs(a) % 2  == abs(b) % 2){
            if(a % 2 != 0){
                return a > b;
            }else{
                return b > a;
            }
        }
        return abs(a)%2 > abs(b)%2;
    }
    return a%m < b%m;
}
int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    while(cin >> n >> m){
        vector<int> v(n);
        for(int i = 0 ; i < n; i++){
            cin >> v[i];
        }
        sort(v.begin(), v.end(), comp);
        cout << n << " "<<  m<< endl;
        for(auto i : v){
            cout << i << endl;
        } 
    }
    return 0;
}