#include<bits/stdc++.h>
using namespace std;
// Función para contar los intercambios usando el algoritmo de Bubble Sort
int count_adjacent_swaps(std::vector<int>& carriages) {
    int swaps = 0;
    int n = carriages.size();
    // Algoritmo Bubble Sort solo intercambia elementos adyacentes.
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (carriages[j] > carriages[j + 1]) {
                swap(carriages[j], carriages[j + 1]);
                swaps++;
            }
        }
    }
    return swaps;
}

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int N;
    cin >> N;

    while (N--) {
        int l;
        std::cin >> l;

        std::vector<int> carriages(l);
        for (int i = 0; i < l; i++) {
            cin >> carriages[i];
        }

        // Si el tren tiene 0 o 1 vagón, no se necesitan intercambios.
        if (l < 2) {
            cout << "Optimal train swapping takes 0 swaps." << std::endl;
        } else {
            int total_swaps = count_adjacent_swaps(carriages);
            cout << "Optimal train swapping takes " << total_swaps << " swaps." << std::endl;
        }
    }

    return 0;
}