#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long volume;
    int name;
    int left, right, parent;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Node> tree(2 * N); // hasta N hojas + N-1 uniones (1-based indexing)

    // fuentes iniciales
    for (int i = 1; i <= N; i++) {
        long long l;
        cin >> l;
        tree[i].volume = l;
        tree[i].name = i; // su propio nombre
        tree[i].left = tree[i].right = tree[i].parent = -1;
    }

    // uniones
    for (int i = 1; i <= N - 1; i++) {
        int a, b;
        cin >> a >> b;
        int id = N + i;
        tree[id].left = a;
        tree[id].right = b;
        tree[a].parent = id;
        tree[b].parent = id;
    }

    // encontramos raíz (última unión)
    int root = 2 * N - 1;

    // función recursiva para calcular volúmenes y nombres
    function<void(int)> dfs = [&](int u) {
        if (u <= N) return; // hoja
        dfs(tree[u].left);
        dfs(tree[u].right);
        tree[u].volume = tree[tree[u].left].volume + tree[tree[u].right].volume;

        int L = tree[u].left, R = tree[u].right;
        if (tree[L].volume > tree[R].volume) tree[u].name = tree[L].name;
        else if (tree[L].volume < tree[R].volume) tree[u].name = tree[R].name;
        else tree[u].name = min(tree[L].name, tree[R].name);
    };
    dfs(root);

    cout << tree[root].name << "\n";

    int Q;
    cin >> Q;
    while (Q--) {
        int ni;
        long long qi;
        cin >> ni >> qi;

        // actualizamos fuente
        tree[ni].volume += qi;

        // propagamos hacia arriba
        int cur = tree[ni].parent;
        while (cur != -1) {
            int L = tree[cur].left, R = tree[cur].right;
            tree[cur].volume = tree[L].volume + tree[R].volume;

            if (tree[L].volume > tree[R].volume) tree[cur].name = tree[L].name;
            else if (tree[L].volume < tree[R].volume) tree[cur].name = tree[R].name;
            else tree[cur].name = min(tree[L].name, tree[R].name);

            cur = tree[cur].parent;
        }

        cout << tree[root].name << "\n";
    }
    return 0;
}
