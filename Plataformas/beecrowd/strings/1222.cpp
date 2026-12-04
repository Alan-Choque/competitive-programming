#include <iostream>
#include <string>
using namespace std;

int main() {
    string linea;
    
    while (getline(cin, linea)) {
        bool mayuscula = true; // Comenzamos con mayúscula

        for (int i = 0; i < linea.size(); i++) {
            char c = linea[i];

            if (isalpha(c)) {
                if (mayuscula) {
                    linea[i] = toupper(c);
                } else {
                    linea[i] = tolower(c);
                }
                mayuscula = !mayuscula; // Alternar el estado
            }
            // Si es espacio, lo dejamos igual y no cambiamos el estado
        }

        cout << linea << endl;
    }

    return 0;
}

