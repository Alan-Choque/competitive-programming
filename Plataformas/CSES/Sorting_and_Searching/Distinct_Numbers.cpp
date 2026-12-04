#include<bits/stdc++.h>
using namespace std;
#define for(i,n) for(int i=0; i<n; i++)
int main(){
    int n, c=1;
    cin >>n;
    vector<int> v(n);
    for(i,n){
        cin >> v[i];
    }
    sort(v.begin(), v.end());
    for(i, n-1){
        if(v[i] != v[i+1]){
            c++;
        }
    }
    cout << c <<endl;
    return 0;
}