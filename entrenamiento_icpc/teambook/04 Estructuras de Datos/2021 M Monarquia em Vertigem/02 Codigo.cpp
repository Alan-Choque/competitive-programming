#include <bits/stdc++.h>
using namespace std;
struct Event {
    int type;
    int x;
    int child;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    cin >> Q;
    vector<Event> events;
    events.reserve(Q);
    vector<vector<int>> children(Q + 2);
    int people = 1;
    for (int i = 0; i < Q; ++i) {
        int type, x;
        cin >> type >> x;
        if (type == 1) {
            int child = ++people;
            children[x].push_back(child);
            events.push_back({type, x, child});
        } else {
            events.push_back({type, x, -1});
        }
    }
    vector<int> ord(people + 1, -1);
    vector<int> who;
    who.reserve(people);
    vector<int> st = {1};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        ord[u] = (int)who.size();
        who.push_back(u);
        for (int i = (int)children[u].size() - 1; i >= 0; --i) {
            st.push_back(children[u][i]);
        }
    }
    set<int> alive;
    alive.insert(ord[1]);
    for (const Event& e : events) {
        if (e.type == 1) {
            alive.insert(ord[e.child]);
        } else {
            alive.erase(ord[e.x]);
            cout << who[*alive.begin()] << '\n';
        }
    }
}