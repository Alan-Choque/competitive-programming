#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; if(!(cin>>n)) return 0;
    vector<string>a(n); for(auto &s:a) cin>>s;
    const int INF=1e9;
    int ans=INF;
    vector<int>d(n*n);
    vector<int>q(n*n);
    auto allowed=[&](char c,int mask){
        char lc=tolower((unsigned char)c);
        int id=lc-'a';
        bool wantUpper=(mask>>id)&1;
        return (bool)isupper((unsigned char)c)==wantUpper;
    };
    int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
    for(int mask=0;mask<(1<<10);++mask){
        if(!allowed(a[0][0],mask)||!allowed(a[n-1][n-1],mask)) continue;
        fill(d.begin(),d.end(),-1);
        int h=0,t=0;
        d[0]=1; q[t++]=0;
        while(h<t){
            int id=q[h++];
            if(d[id]>=ans) continue;
            int x=id/n,y=id%n;
            for(int k=0;k<4;k++){
                int nx=x+dx[k],ny=y+dy[k];
                if(nx<0||nx>=n||ny<0||ny>=n) continue;
                int ni=nx*n+ny;
                if(d[ni]!=-1||!allowed(a[nx][ny],mask)) continue;
                d[ni]=d[id]+1;
                q[t++]=ni;
            }
        }
        if(d[n*n-1]!=-1) ans=min(ans,d[n*n-1]);
    }
    cout<<(ans==INF?-1:ans)<<'\n';
}
