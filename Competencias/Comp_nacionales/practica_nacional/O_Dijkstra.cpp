// #include <bits/stdc++.h>
// using namespace std;

// int main() {
//     ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

//     int n, m;
//     cin >> n >> m;

//     vector<vector<pair<int,int>>> adjList(n + 1);

//     for(int i = 0; i < m; i++){
//         int u, v, w;
//         cin >> u >> v >> w;
//         adjList[u].push_back({v, w});
//         adjList[v].push_back({u, w});
//     }

//     vector<int> dist(n + 1, INT_MAX);
//     vector<int> par(n + 1, -1);

//     priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
//     dist[1] = 0;
//     pq.push({0, 1});

//     while(!pq.empty()){
//         auto [d, u] = pq.top(); pq.pop();

//         if(d > dist[u]) continue;

//         for(auto &[v, w] : adjList[u]){
//             if(dist[u] + w < dist[v]){
//                 dist[v] = dist[u] + w;
//                 par[v] = u;
//                 pq.push({dist[v], v});
//             }
//         }
//     }

//     if(dist[n] == INT_MAX){
//         cout << "-1\n";
//     } else {
//         vector<int> path;
//         for(int v = n; v != -1; v = par[v]) path.push_back(v);
//         reverse(path.begin(), path.end());
//         for(int i = 0; i < path.size(); i++){
//             if(i) cout << " ";
//             cout << path[i];
//         }
//         cout << "\n";
//     }

//     return 0;
// }
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> adj(n + 1);
    for(int i = 0; i < m; i++){
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<int> dist(n + 1, INT_MAX);
    vector<int> pred(n + 1, -1);
    vector<bool> visited(n + 1, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[1] = 0;
    pq.push({0, 1});

    while(!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if(visited[u]) continue;
        visited[u] = true;
        for(auto &[v, w] : adj[u]) {
            if(!visited[v] && dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                pred[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    if(dist[n] == INT_MAX){
        cout << "-1\n";
    } else {
        vector<int> prev;
        for(int v = n; v != -1; v = pred[v]) prev.push_back(v);
        reverse(prev.begin(), prev.end());

        for(size_t i = 0; i < prev.size(); i++){
            if(i) cout << " ";
            cout << prev[i];
        }
        cout << "\n";
    }
    return 0;
}
