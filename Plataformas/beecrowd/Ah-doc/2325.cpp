#include <iostream>
#include <map>
#include <set>
using namespace std;
int main() {
    int n, m;
    map<int, int> mapa;
    set<int> instalar;
    cin>>n>>m;
    for (int i = 0; i < n; i++) {
        int programa, codigo;
        cin>>programa>>codigo;
        mapa[programa] = codigo;
    }
    while (m--) {
        int actual, version;
        cin>>actual>>version;
        if (mapa[actual] < version) {
            mapa[actual] = version;
            instalar.insert(actual);
        }
    }
    for (set<int>::iterator it = instalar.begin(); it != instalar.end(); it++) {
        cout<<*it<<" "<<mapa[*it]<<endl;
    }
    return 0;
}
