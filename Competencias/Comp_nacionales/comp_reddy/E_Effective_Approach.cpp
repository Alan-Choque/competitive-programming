#include<bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    vector<int> pos(100001);
    for (int i = 0; i < n; ++i) {
        int val;
        cin >> val;
        pos[val] = i; // almacenar el indice de cada numero
    }
    int m;
    cin >> m;
    ll vasya_comparisons = 0;
    ll petya_comparisons = 0;
    for (int i = 0; i < m; ++i) {
        int query_val;
        cin >> query_val;
        // Obtener el indice de cada numero
        int index = pos[query_val];
        // Vasya's comparisons: indice + 1 (ya que 1-based comparisons)
        vasya_comparisons += (index + 1);
        //Petya's comparisons: (n - 1 - indice) + 1 = n - indice
        petya_comparisons += (n - index);
    }
    cout << vasya_comparisons << " " << petya_comparisons << endl;
    return 0;
}
