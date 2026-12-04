#include <iostream>
#include <cmath>
#include <optional>

int main() {
    int a, b, c, d;
    std::cin >> a >> b >> c >> d;

    int limit = static_cast<int>(std::ceil(std::sqrt(c) + 10.0));
    std::optional<int> resultado;

    for (int i = a; i <= limit; i += a) {
        if (i % b == 0) continue;
        if (d % i == 0) continue;
        if (c % i != 0) continue;

        resultado = i;
        break;
    }

    if (!resultado) {
        for (int i : {c / 2, c}) {
            if (i % a == 0 && i % b != 0 && d % i != 0 && c % i == 0) {
                resultado = i;
                break;
            }
        }
    }

    std::cout << (resultado.value_or(-1)) << '\n';
    return 0;
}

