#include <iostream>
#include <vector>
#include <string>
using namespace std;

string find_winner(vector<pair<string, int>>& children) {
    bool clockwise = true;
    int index = 0;
    int token = children[index].second;

    while (children.size() > 1) {
        clockwise = (token % 2 == 0);

        if (!clockwise) {
            index = (index + token) % (int)children.size();
        } else {
            index = (index - token) % (int)children.size();
            if (index < 0) index += children.size();
        }

        token = children[index].second;
        children.erase(children.begin() + index);

        clockwise = (token % 2 == 0);
        if (!clockwise) {
            if (index == 0) {
                index = (int)children.size() - 1;
            } else {
                index -= 1;
            }
        }
    }

    return children[0].first;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num_children;
    while (cin >> num_children && num_children != 0) {
        vector<pair<string, int>> children(num_children);
        for (int i = 0; i < num_children; i++) {
            cin >> children[i].first >> children[i].second;
        }
        cout << "Vencedor(a): " << find_winner(children) << "\n";
    }
}
