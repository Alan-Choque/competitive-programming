#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    while (true) {
        int n1, n2, n3;
        cin >> n1 >> n2 >> n3;
        
        if (n1 == 0 && n2 == 0 && n3 == 0) {
            break;
        }

        int figuras = 0;
        string comandos;
        char sentido = 'x';
        int linha = 0, coluna = 0;

        vector<vector<char>> arena(n1, vector<char>(n2));

        // Lee la arena y encuentra la posición inicial
        for (int i = 0; i < n1; i++) {
            for (int j = 0; j < n2; j++) {
                cin >> arena[i][j];
                if (sentido == 'x') {
                    if (arena[i][j] == 'N') {
                        sentido = 'N';
                        linha = i;
                        coluna = j;
                    } else if (arena[i][j] == 'S') {
                        sentido = 'S';
                        linha = i;
                        coluna = j;
                    } else if (arena[i][j] == 'L') {
                        sentido = 'L';
                        linha = i;
                        coluna = j;
                    } else if (arena[i][j] == 'O') {
                        sentido = 'O';
                        linha = i;
                        coluna = j;
                    }
                }
            }
        }

        cin >> comandos;

        // Procesa los comandos
        for (char comando : comandos) {
            if (comando == 'D') {
                if (sentido == 'N') sentido = 'L';
                else if (sentido == 'S') sentido = 'O';
                else if (sentido == 'L') sentido = 'S';
                else if (sentido == 'O') sentido = 'N';
            } else if (comando == 'E') {
                if (sentido == 'N') sentido = 'O';
                else if (sentido == 'S') sentido = 'L';
                else if (sentido == 'L') sentido = 'N';
                else if (sentido == 'O') sentido = 'S';
            } else {
                if (sentido == 'N') {
                    if (linha - 1 >= 0 && arena[linha - 1][coluna] != '#') {
                        linha--;
                        if (arena[linha][coluna] == '*') {
                            figuras++;
                            arena[linha][coluna] = '.';
                        }
                    }
                } else if (sentido == 'S') {
                    if (linha + 1 < n1 && arena[linha + 1][coluna] != '#') {
                        linha++;
                        if (arena[linha][coluna] == '*') {
                            figuras++;
                            arena[linha][coluna] = '.';
                        }
                    }
                } else if (sentido == 'L') {
                    if (coluna + 1 < n2 && arena[linha][coluna + 1] != '#') {
                        coluna++;
                        if (arena[linha][coluna] == '*') {
                            figuras++;
                            arena[linha][coluna] = '.';
                        }
                    }
                } else if (sentido == 'O') {
                    if (coluna - 1 >= 0 && arena[linha][coluna - 1] != '#') {
                        coluna--;
                        if (arena[linha][coluna] == '*') {
                            figuras++;
                            arena[linha][coluna] = '.';
                        }
                    }
                }
            }
        }

        cout << figuras << endl;
    }
    return 0;
}

