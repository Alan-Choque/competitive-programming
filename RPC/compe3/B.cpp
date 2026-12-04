#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct Node {
    char type;
    int nch;
    int value;
    vector<Node*> children;
    int change;
    Node(char t, int n, int v) : type(t), nch(n), value(v), change(0) {}
};

void dfs(Node* n) {
    if (n->nch == 0) {
        n->change = 1;
        return;
    }
    int m = 1e9;
    int sum = 0;
    if (n->type == 'A') {
        bool value = true;
        for (Node* c : n->children) {
            dfs(c);
            value = value && c->value;
            if (c->value) m = min(m, c->change);
            else sum += c->change;
        }
        n->value = value;
        if (value) n->change = m;
        else n->change = sum;
    } else {
        bool value = false;
        for (Node* c : n->children) {
            dfs(c);
            value = value || c->value;
            if (c->value) sum += c->change;
            else m = min(m, c->change);
        }
        n->value = value;
        if (value) n->change = sum;
        else n->change = m;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int l;
    string type_str;
    cin >> l >> type_str;
    int curtype = (type_str == "O" ? 1 : 0);
    int nroot;
    cin >> nroot;
    vector<Node*> nodes;
    nodes.push_back(new Node(type_str[0], nroot, (curtype == 0 ? 1 : 0)));
    int next_node = 0;
    string line;
    for (int i = 1; i < l; i++) {
        curtype = 1 - curtype;
        getline(cin >> ws, line);
        stringstream ss(line);
        string v;
        while (ss >> v) {
            for (int j = 0; j < nodes[next_node]->nch; j++) {
                if (j > 0) ss >> v;
                if (v == "F" || v == "T") {
                    bool val = (v == "T");
                    Node* temp = new Node("AO"[curtype], 0, val);
                    nodes[next_node]->children.push_back(temp);
                } else {
                    int n_ch = stoi(v);
                    Node* temp = new Node("AO"[curtype], n_ch, (curtype == 0 ? 1 : 0));
                    nodes[next_node]->children.push_back(temp);
                    nodes.push_back(temp);
                }
            }
            next_node++;
        }
    }
    dfs(nodes[0]);
    cout << nodes[0]->change << "\n";
    return 0;
}
