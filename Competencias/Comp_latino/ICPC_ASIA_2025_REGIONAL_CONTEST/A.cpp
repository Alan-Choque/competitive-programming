#include<bits/stdc++.h>

using namespace std;

int main(){
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> v = {n, m, k};
    sort(v.begin(), v.end());
    if(v[2] - v[0] >= 10){
        cout << "check again" << endl;
    }else{
        cout << "final " << v[1] << endl;
    }
}