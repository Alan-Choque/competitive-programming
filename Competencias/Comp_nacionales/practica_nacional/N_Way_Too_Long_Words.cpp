#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin>>n;
    while(n--){
        string cadena;
        cin>>cadena;
        if(cadena.size() <= 10){
            cout<<cadena<<endl;
        }else{
            cout<<cadena[0]<<cadena.size()-2<<cadena[cadena.size() - 1]<<endl;
        }
        
    }
    return 0;
}