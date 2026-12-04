#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, k, m;
    while (std::cin >> N >> k >> m && (N != 0 || k != 0 || m != 0)) {
        vector<int> circulo;
        for (int i = 1; i <= N; ++i) {
            circulo.push_back(i);
        }
        int restantes = N;
        int idx_k = -1;
        int idx_m = N;

        bool es_primer_par = true;
        while (restantes > 0) {
            
            int pasos_k = 0;
            while (pasos_k < k) {
                idx_k = (idx_k + 1) % N; 
                if (circulo[idx_k] != 0) { 
                    pasos_k++; 
                }
            }

            int pasos_m = 0;
            while (pasos_m < m) {
                idx_m = (idx_m - 1 + N) % N; 
                if (circulo[idx_m] != 0) { 
                    pasos_m++;
                }
            }

            if (!es_primer_par) {
                cout << ",";
            }
            es_primer_par = false; 

            int persona_k = circulo[idx_k];
            int persona_m = circulo[idx_m];

            if (idx_k == idx_m) {
                cout << setw(3) << persona_k;
                restantes -= 1;
                circulo[idx_k] = 0; 
            } else {
                cout << setw(3) << persona_k << setw(3) << persona_m;
                restantes -= 2;
                circulo[idx_k] = 0;
                circulo[idx_m] = 0;
            }
        }
        std::cout << "\n"; 
    }
    return 0;
}