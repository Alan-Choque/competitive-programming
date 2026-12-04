#include<bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n, t;
    cin >> n >> t;
    string s;
    cin >> s;
    for (int x = 0; x < t; x++) {
        for (int i = 0; i < n - 1; ++i) {
            if (s[i] == 'B' && s[i+1] == 'G') {
                swap(s[i], s[i+1]);
                i++; 
            }
        }
    }
    cout << s << endl;
    return 0;
}
