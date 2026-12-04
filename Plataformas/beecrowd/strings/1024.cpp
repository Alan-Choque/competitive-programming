#include<iostream>
#include<string>
#include<algorithm>

using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    cin.ignore();
    while(t--){
        string cadena;
        getline(cin, cadena);
        for(int i=0 ; i <cadena.size(); i++){
            if((cadena[i] <= 90 && cadena[i] >= 65) || (cadena[i] >= 97 && cadena[i] <= 122)){
                cadena[i] += 3;
            }
        }
        reverse(cadena.begin(), cadena.end());
        for(int i = cadena.size()/2; i<cadena.size(); i++){\
            cadena[i] -= 1;
            
        }
        cout<<cadena<<endl;
    }
}