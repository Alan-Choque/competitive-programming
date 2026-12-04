#include <bits/stdc++.h>
using namespace std;

bool comp(const pair<string, pair<string,string>>& a,
        const pair<string, pair<string,string>>& b) {
    if (a.second.first != b.second.first)
        return a.second.first < b.second.first;
    if (a.second.second != b.second.second) {
        string order = "PMG"; 
        return order.find(a.second.second) < order.find(b.second.second);
    }
    return a.first < b.first;
}

int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int N;
    bool firstCase = true;
    while (cin >> N && N) {
        vector<pair<string, pair<string,string>>> camisetas;
        string nombre, color, talla;
        cin.ignore();
        for (int i = 0; i < N; i++) {
            getline(cin, nombre);
            cin >> color >> talla;
            cin.ignore();
            camisetas.push_back({nombre, {color, talla}});
        }

        sort(camisetas.begin(), camisetas.end(), comp);

        if (!firstCase) cout << "\n";
        firstCase = false;

        for (auto &c : camisetas) {
            cout << c.second.first << " " << c.second.second << " " << c.first << "\n";
        }
    }
    return 0;
}
