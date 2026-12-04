#include <iostream>
#define MAXN 110
#define MAXL 11000
using namespace std;
int tab[MAXN][MAXL], n, x, y, suma, valores[MAXN], teste = 1;
bool verificar;
void dp(int obj, int valor) {
    if (verificar) return;
    if (tab[obj][valor] != -1) return;
    tab[obj][valor] = 1;
    if (valor == suma) {
        verificar = true;
        return;
    }
    if (obj > n || valor > suma) return;
    dp(obj + 1, valor + valores[obj]);
    dp(obj + 1, valor);
}
int main() {
    while (cin>>x>>y>>n) {
        if (n == 0 && x == 0 && y == 0) break;
        cout<<"Teste "<<teste++<<endl;
        verificar = false;
        suma = (x + y);
        for (int i = 1; i <= n; i++) {
            cin>>valores[i];
            suma += valores[i];
        }
        if (suma % 2) {
            cout<<"N\n\n";
            continue;
        }
        for (int i = 1; i <= n + 3; i++)
            for (int j = 0; j <= suma + 10; j++) tab[i][j] = -1;
        suma /= 2;
        suma -= x;
        dp(1, 0);
        if (verificar)
            cout<<"S\n\n";
        else
            cout<<"N\n\n";
    }
    return 0;
}
