#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

using namespace std;

// Verifica si 'a' es una subcadena consecutiva de 'b'
bool isSubstr(const string& a, const string& b) {
    return b.find(a) != string::npos;
}

// DFS con memorización (DP)
int dfs(int u, const vector<vector<int>>& graph, vector<int>& dp) {
    if (dp[u] != -1) return dp[u];
    int max_len = 1;
    for (int v : graph[u]) {
        max_len = max(max_len, 1 + dfs(v, graph, dp));
    }
    return dp[u] = max_len;
}

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<string> strings(N);
        unordered_map<string, int> index;
        
        for (int i = 0; i < N; ++i) {
            cin >> strings[i];
            index[strings[i]] = i;
        }

        // Ordenar por longitud para comparar solo strings más largos
        vector<int> order(N);
        for (int i = 0; i < N; ++i) order[i] = i;
        sort(order.begin(), order.end(), [&](int a, int b) {
            return strings[a].size() < strings[b].size();
        });

        // Construir el grafo
        vector<vector<int>> graph(N);
        for (int i = 0; i < N; ++i) {
            int u = order[i];
            for (int j = i + 1; j < N; ++j) {
                int v = order[j];
                if (strings[v].find(strings[u]) != string::npos) {
                    graph[u].push_back(v);
                }
            }
        }

        // Calcular la secuencia más larga con DFS y DP
        vector<int> dp(N, -1);
        int res = 0;
        for (int i = 0; i < N; ++i) {
            res = max(res, dfs(i, graph, dp));
        }

        cout << res << '\n';
    }
    return 0;
}