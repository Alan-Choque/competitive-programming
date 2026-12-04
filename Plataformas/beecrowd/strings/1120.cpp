#include <iostream>
#include <string>
using namespace std;

int main() {
    string D, N;

    while (cin >> D >> N) {
        if (D == "0" && N == "0") break;

        string resultado;
        for (char c : N) {
            if (c != D[0]) {
                resultado += c;
            }
        }

        // Eliminar ceros a la izquierda
        int i = 0;
        while (i < resultado.size() && resultado[i] == '0') {
            i++;
        }
        resultado = resultado.substr(i);

        if (resultado.empty()) {
            cout << 0 << endl;
        } else {
            cout << resultado << endl;
        }
    }

    return 0;
}
