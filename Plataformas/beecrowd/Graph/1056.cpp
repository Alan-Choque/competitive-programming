#include <cstdio>
#include <vector>
#define MAX_NODOS 210
using namespace std;

int valores[MAX_NODOS], cantidad_A, cantidad_B;
vector<int> emparejamiento, visitado, grafo[MAX_NODOS];

int AumentarCamino(int nodo_A) {
    if (visitado[nodo_A]) return 0;
    visitado[nodo_A] = 1;
    for (int i = 0; i < (int)grafo[nodo_A].size(); i++) {
        int nodo_B = grafo[nodo_A][i];
        if (emparejamiento[nodo_B] == -1 || AumentarCamino(emparejamiento[nodo_B])) {
            emparejamiento[nodo_B] = nodo_A;
            return 1;
        }
    }
    return 0;
}

int main() {
    int casos_prueba;
    scanf("%d", &casos_prueba);
    for (int caso = 1; caso <= casos_prueba; caso++) {
        for (int i = 0; i < MAX_NODOS; i++) grafo[i].clear();
        emparejamiento.clear();
        visitado.clear();
        scanf("%d", &cantidad_A);
        for (int i = 1; i <= cantidad_A; i++) scanf("%d", &valores[i]);
        scanf("%d", &cantidad_B);
        for (int i = cantidad_A + 1; i <= cantidad_A + cantidad_B; i++) scanf("%d", &valores[i]);

        for (int i = 1; i <= cantidad_A; i++) {
            for (int j = cantidad_A + 1; j <= cantidad_A + cantidad_B; j++) {
                if (valores[i] == valores[j] || 
                    (valores[i] != 0 && (valores[j] % valores[i]) == 0))
                    grafo[i].push_back(j);
            }
        }

        int max_emparejamiento = 0;
        emparejamiento.assign(cantidad_A + cantidad_B + 10, -1);
        for (int i = 1; i <= cantidad_A; i++) {
            visitado.assign(cantidad_A + 10, 0);
            max_emparejamiento += AumentarCamino(i);
        }
        printf("Case %d: %d\n", caso, max_emparejamiento);
    }
    return 0;
}
