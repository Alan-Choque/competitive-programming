#include <bits/stdc++.h> 
    using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    double a, b, c, d, e, avg1;
    cin >> a >> b >> c >> d;
    avg1 = (a * 2 + b * 3 + c * 4 + d) / 10;
    cout << fixed << setprecision(1) << "Media: " << avg1 << endl;

    if (avg1 >= 7.0) {
        cout << "Aluno aprovado." << endl;
    } else if (avg1 >= 5.0) {
        cout << "Aluno em exame." << endl;
        cin >> e;
        cout << "Nota do exame: " << e << endl;
        if (((avg1 + e) / 2.0) >= 5.0) {
            cout << "Aluno aprovado." << endl;
        } else {
            cout << "Aluno reprovado." << endl;
        }
        cout << "Media final: " << (avg1 + e) / 2.0 << endl;
    } else {
        cout << "Aluno reprovado." << endl;
    }
    return 0;
}