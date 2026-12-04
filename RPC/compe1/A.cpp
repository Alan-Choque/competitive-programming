#include<bits/stdc++.h>
using namespace std;

int main(){
    vector<int> v(10);
    for(int i =0 ; i < 10; i++){
        cin >> v[i];
    }
    long long maximo = 1;
    for(int i : v){
        maximo *= (i + 1);
    }
    cout << maximo - 1 << endl;
}