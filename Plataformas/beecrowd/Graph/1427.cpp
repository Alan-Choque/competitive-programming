#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

const int INF = numeric_limits<int>::max();

int main() {
    int casos;
    cin >> casos;
    
    while (casos--) {
        int ordem;
        cin >> ordem;
        
        unordered_map<int, string> indice_a_nombre;
        unordered_map<string, int> nombre_a_indice;
        vector<vector<int>> grafo(ordem, vector<int>(ordem));
        vector<vector<int>> padre(ordem, vector<int>(ordem));
        
        for (int i = 0; i < ordem; ++i) {
            string nombre;
            cin >> nombre;
            indice_a_nombre[i] = nombre;
            nombre_a_indice[nombre] = i;
        }
        
        for (int i = 0; i < ordem; ++i) {
            for (int j = 0; j < ordem; ++j) {
                int peso;
                cin >> peso;
                if (peso == -1) {
                    grafo[i][j] = INF;
                    padre[i][j] = -1;
                } else {
                    grafo[i][j] = peso;
                    padre[i][j] = j;
                }
            }
        }
        for (int k = 0; k < ordem; ++k) {
            for (int i = 0; i < ordem; ++i) {
                for (int j = 0; j < ordem; ++j) {
                    if (grafo[i][k] != INF && grafo[k][j] != INF && grafo[i][k] + grafo[k][j] < grafo[i][j]) {
                        grafo[i][j] = grafo[i][k] + grafo[k][j];
                        padre[i][j] = padre[i][k];
                    }
                }
            }
        }
        
        int consultas;
        cin >> consultas;
        
        while (consultas--) {
            string empleado, partida, destino;
            cin >> empleado >> partida >> destino;
            
            int inicio = nombre_a_indice[partida];
            int fin = nombre_a_indice[destino];
            
            if (padre[inicio][fin] == -1) {
                cout << "Sorry Mr " << empleado << " you can not go from " << partida << " to " << destino << "\n";
            } else {
                cout << "Mr " << empleado << " to go from " << partida << " to " << destino
                    << ", you will receive " << grafo[inicio][fin] << " euros\n";
                
                vector<int> camino;
                int actual = inicio;
                camino.push_back(actual);
                
                while (actual != fin) {
                    actual = padre[actual][fin];
                    camino.push_back(actual);
                }
                
                cout << "Path:";
                for (int nodo : camino) {
                    cout << " " << indice_a_nombre[nodo];
                }
                cout << "\n";
            }
        }
    }
    
    return 0;
}
