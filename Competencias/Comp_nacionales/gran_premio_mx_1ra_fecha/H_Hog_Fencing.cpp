#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n;
    cin >> n;
    int semi_perimetro = n / 2;
    int lado1 = semi_perimetro / 2;
    int lado2 = semi_perimetro - lado1;
    int area = lado1 * lado2;
    cout << area << endl;
    
    return 0;
}