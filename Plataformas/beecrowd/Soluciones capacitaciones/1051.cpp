#include <bits/stdc++.h> // Incluye la mayoría de las librerías estándar de C++
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    double income;
    double tax_amount;

    cin >> income;

    if (income > 0.00 && income <= 2000.00) {
        cout << "Isento" << endl;
    } else if (income >= 2000.01 && income <= 3000.00) {
        tax_amount = (income - 2000.00) * 0.08;
        cout << fixed << setprecision(2) << "R$ " << tax_amount << endl;
    } else if (income >= 3000.01 && income <= 4500.00) {
        tax_amount = (1000.00 * 0.08) + (income - 3000.00) * 0.18;
        cout << fixed << setprecision(2) << "R$ " << tax_amount << endl;
    } else {
        tax_amount = (1000.00 * 0.08) + (1500.00 * 0.18) + (income - 4500.00) * 0.28;
        cout << fixed << setprecision(2) << "R$ " << tax_amount << endl;
    }

    return 0;
}