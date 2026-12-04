#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
template<class T>
using ordered_set = tree<
    T,
    null_type,
    less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ordered_set<pair<int,int>> os;
    int q;
    cin >> q;
    int id = 0;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int x;
            cin >> x;
            os.insert({x, id++});
        } else if (type == 2) {
            int k;
            cin >> k;
            if (k < 0 || k >= (int)os.size()) {
                cout << "INVALID\n";
            } else {
                cout << os.find_by_order(k)->first << '\n';
            }
        } else {
            int x;
            cin >> x;
            // cantidad de valores estrictamente menores que x
            cout << os.order_of_key({x, -1}) << '\n';
        }
    }
    return 0;
}