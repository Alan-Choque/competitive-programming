#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int a , b;
    cin >> a >> b;
    if( a > b && a  % b == 0)
    {
        cout << "Sao Multiplos"<<endl;
    }else if(b % a == 0){
        cout << "Sao Multiplos"<<endl;
    }else{
        cout << "Nao sao Multiplos" << endl;
    }
    return 0;
}