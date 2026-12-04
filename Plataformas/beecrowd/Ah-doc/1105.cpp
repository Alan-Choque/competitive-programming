#include <iostream>
#include <vector>
using namespace std;

int main() {
    while (true) {
        int n1, n2;
        cin >> n1 >> n2;
        
        if (n1 == 0 && n2 == 0) {
            break;
        }

        vector<int> reservas(n1);
        for (int i = 0; i < n1; i++) {
            cin >> reservas[i];
        }

        for (int i = 0; i < n2; i++) {
            int deb1, deb2, cantidad;
            cin >> deb1 >> deb2 >> cantidad;
            reservas[deb1 - 1] -= cantidad;
            reservas[deb2 - 1] += cantidad;
        }

        bool deubom = true;
        for (int reserva : reservas) {
            if (reserva < 0) {
                deubom = false;
                cout << "N" << endl;
                break;
            }
        }

        if (deubom) {
            cout << "S" << endl;
        }
    }
    return 0;
}

