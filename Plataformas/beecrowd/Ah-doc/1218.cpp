#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int caso = 1;
    string a;

    while (true) {
        try {
            getline(cin, a);
            if (a.empty()) {
                break;
            }
            if (caso > 1) {
                cout << endl;
            }

            string line;
            getline(cin, line);
            vector<string> lista;
            size_t pos = 0;
            while ((pos = line.find(" ")) != string::npos) {
                lista.push_back(line.substr(0, pos));
                line.erase(0, pos + 1);
            }
            lista.push_back(line);  // Agregar el último elemento

            int pares = 0, m = 0, f = 0;

            for (size_t i = 0; i < lista.size(); i += 2) {
                if (lista[i] == a) {
                    pares++;
                    if (lista[i + 1] == "M") {
                        m++;
                    } else if (lista[i + 1] == "F") {
                        f++;
                    }
                }
            }

            cout << "Caso " << caso << ":" << endl;
            cout << "Pares Iguais: " << pares << endl;
            cout << "F: " << f << endl;
            cout << "M: " << m << endl;
            caso++;

        } catch (const exception& e) {
            break;
        }
    }

    return 0;
}

