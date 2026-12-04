#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    vector<long long> poblacion(n + 1);
    int conti = sqrt(n);
    vector<long long> bloque((n / conti) + 2, 0);
    for(int i = 1; i <= n; i++){
        cin >> poblacion[i];
        bloque[i / conti] += poblacion[i];
    }
    int t;
    cin >> t;
    while(t--){
        char tipo;
        cin >> tipo;
        if(tipo == 'U'){
            int pais;
            long long cambio;
            cin >> pais >> cambio;
            poblacion[pais] += cambio;
            bloque[pais / conti] += cambio;
        }else{
            int PI, PF;
            cin >> PI >> PF;
            long long total = 0;
            int i = PI;
            while(i <= PF && i % conti != 0){
                total += poblacion[i];
                i++;
            }
            while(i + conti <= PF){
                total += bloque[i / conti];
                i += conti;
            }
            while(i <= PF){
                total += poblacion[i];
                i++;
            }
            cout << total << endl;
        }
    }
}