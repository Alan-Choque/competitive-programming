#include<bits/stdc++.h>
using namespace std;
int c = 0;
int fib(int n){
    c++;
    if(n == 0) return 0;
    if(n == 1) return 1;
    return fib(n-1) + fib(n-2);
}
int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int t;
    cin >> t;
    while(t--){
        c = -1;
        int n;
        cin >> n;
        int fibo = fib(n);
        cout << "fib(" << n << ") = " << c << " calls = " << fibo << endl;
    }
}

disenar herramientas que permitan el uso eficiente de parameetro en capa 3

marco teorico: direccionamienti ip MAC NIC, dirrecion IP, direccion virtual