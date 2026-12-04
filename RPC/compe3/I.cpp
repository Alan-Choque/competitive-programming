#include <iostream>
#include <istream>
#include <vector>
#include <sstream>
using namespace std;

int n;
vector<vector<int>> pyr;
const int EMPTY = 100;

void tryFill() {
    for (int pass = 0; pass < 200; pass++) {
        for (int i = 0; i + 1 < n; i++)
            for (int j = 0; j <= i; j++) {
                int &p = pyr[i][j], &l = pyr[i+1][j], &r = pyr[i+1][j+1];
                if (p != EMPTY && l != EMPTY && r == EMPTY) { r = p - l; }
                else if (p != EMPTY && r != EMPTY && l == EMPTY) { l = p - r; }
                else if (l != EMPTY && r != EMPTY && p == EMPTY) { p = l + r; }
            }
        for (int i = n - 2; i >= 0; i--)
            for (int j = 0; j <= i; j++) {
                int &p = pyr[i][j], &l = pyr[i+1][j], &r = pyr[i+1][j+1];
                if (p != EMPTY && l != EMPTY && r == EMPTY) { r = p - l; }
                else if (p != EMPTY && r != EMPTY && l == EMPTY) { l = p - r; }
                else if (l != EMPTY && r != EMPTY && p == EMPTY) { p = l + r; }
            }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;
    cin.ignore();
    pyr.resize(n);
    for (int i = 0; i < n; i++) {
        pyr[i].resize(i + 1);
        string line;
        getline(cin, line);
        istringstream ss(line);
        for (int j = 0; j <= i; j++) ss >> pyr[i][j];
    }

    tryFill();

    bool hasEmpty = false, contradiction = false;
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= i; j++) {
            if (pyr[i][j] == EMPTY) hasEmpty = true;
            else if (pyr[i][j] < -99 || pyr[i][j] > 99) contradiction = true;
        }
    for (int i = 0; i + 1 < n; i++)
        for (int j = 0; j <= i; j++)
            if (pyr[i][j] != EMPTY && pyr[i+1][j] != EMPTY && pyr[i+1][j+1] != EMPTY)
                if (pyr[i][j] != pyr[i+1][j] + pyr[i+1][j+1]) contradiction = true;

    if (contradiction) cout << "no solution\n";
    else if (hasEmpty) cout << "ambiguous\n";
    else {
        cout << "solvable\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                if (j > 0) cout << " ";
                cout << pyr[i][j];
            }
            cout << "\n";
        }
    }
    return 0;
}
