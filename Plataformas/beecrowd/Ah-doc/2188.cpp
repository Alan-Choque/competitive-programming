#include<iostream>
#define INF 10010
#define NEGINF -INF
using namespace std;
int main() {
    int teste = 1, n;
    while (cin>>n && n) {
        cout<<"Teste "<<teste++<<endl;
        int x1 = NEGINF, y1 = INF, x2 = INF, y2 = NEGINF;
        for (int k = 0; k < n; k++) {
            int x3, y3, x4, y4;
            cin>>x3>>y3>>x4>>y4;
            if (x3 > x1) x1 = x3;
            if (y3 < y1) y1 = y3;
            if (x4 < x2) x2 = x4;
            if (y4 > y2) y2 = y4;
        }
        if (x1 > x2 || y2 > y1)
            cout<<"nenhum\n\n";
        else
            cout<<x1<<" "<<y1<<" "<<x2<<" "<<y2<<endl;
    }
    return 0;
}
