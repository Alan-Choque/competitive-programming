#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    int kg = 0;
    double custo = 0.0;

    for (int i = 0; i < n; i++) {
        double valor;
        cin >> valor;
        
        cin.ignore();  // Para ignorar el salto de línea después de leer el valor
        string compra;
        getline(cin, compra);
        
        // Contamos la cantidad de elementos en la compra (separados por espacio)
        int quantidade = 0;
        size_t pos = 0;
        while ((pos = compra.find(" ", pos)) != string::npos) {
            quantidade++;
            pos++;
        }
        quantidade++;  // Para contar el último elemento

        kg += quantidade;
        custo += valor;
        cout << "day " << i + 1 << ": " << quantidade << " kg" << endl;
    }

    double kgPorDia = static_cast<double>(kg) / n;
    double custoPorDia = custo / n;

    cout << fixed;
    cout.precision(2);
    cout << kgPorDia << " kg by day" << endl;
    cout << "R$ " << custoPorDia << " by day" << endl;

    return 0;
}

