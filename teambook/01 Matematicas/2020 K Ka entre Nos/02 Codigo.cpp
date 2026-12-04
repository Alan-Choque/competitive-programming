#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int P,F;
    cin>>P>>F;
    vector<vector<int>> g(P);
    for(int i=0;i<F;i++){
        int a,b;cin>>a>>b;--a;--b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<bitset<101>> a(P);
    for(int i=0;i<P;i++){
        for(int v:g[i]) a[i].flip(v);
        if((int)g[i].size()%2==0) a[i][P]=1;
        else a[i].flip(i);
    }
    int row=0;
    for(int col=0;col<P && row<P;col++){
        int sel=-1;
        for(int i=row;i<P;i++) if(a[i][col]) {sel=i;break;}
        if(sel==-1) continue;
        swap(a[sel],a[row]);
        for(int i=0;i<P;i++) if(i!=row && a[i][col]) a[i]^=a[row];
        row++;
    }
    for(int i=0;i<P;i++){
        bool any=false;
        for(int j=0;j<P;j++) any |= a[i][j];
        if(!any && a[i][P]){
            cout<<"N\n";
            return 0;
        }
    }
    cout<<"Y\n";
}