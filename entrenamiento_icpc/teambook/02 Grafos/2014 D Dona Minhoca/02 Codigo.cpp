#include <bits/stdc++.h>
using namespace std;
using ll=long long;
const ll INF=(1LL<<60);
struct Edge{int u,v,w;};
struct Cycle{ll len; vector<int> vs;};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m; if(!(cin>>n>>m)) return 0;
    vector<Edge> edges(m);
    vector<vector<pair<int,int>>> g(n);
    for(int i=0;i<m;i++){
        int u,v,w;cin>>u>>v>>w;--u;--v;
        edges[i]={u,v,w};
        g[u].push_back({v,i});g[v].push_back({u,i});
    }
    vector<int> tin(n,-1), low(n), estack;
    int timer=0;
    vector<Cycle> cycles;
    function<void(int,int)> dfs=[&](int u,int pe){
        tin[u]=low[u]=timer++;
        for(auto [v,eid]:g[u]){
            if(eid==pe) continue;
            if(tin[v]==-1){
                estack.push_back(eid);
                dfs(v,eid);
                low[u]=min(low[u],low[v]);
                if(low[v]>=tin[u]){
                    vector<int> comp;
                    while(true){
                        int e=estack.back();estack.pop_back();
                        comp.push_back(e);
                        if(e==eid) break;
                    }
                    if(comp.size()>1){
                        ll len=0;
                        vector<int> vs;
                        for(int e:comp){
                            len+=edges[e].w;
                            vs.push_back(edges[e].u);
                            vs.push_back(edges[e].v);
                        }
                        sort(vs.begin(),vs.end());
                        vs.erase(unique(vs.begin(),vs.end()),vs.end());
                        cycles.push_back({len,move(vs)});
                    }
                }
            }else if(tin[v]<tin[u]){
                estack.push_back(eid);
                low[u]=min(low[u],tin[v]);
            }
        }
    };
    for(int i=0;i<n;i++) if(tin[i]==-1) dfs(i,-1);
    int qn;cin>>qn;
    vector<ll> dist(n);
    while(qn--){
        int s; ll worm;cin>>s>>worm;--s;
        fill(dist.begin(),dist.end(),INF);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
        dist[s]=0;pq.push({0,s});
        while(!pq.empty()){
            auto [d,u]=pq.top();pq.pop();
            if(d!=dist[u]) continue;
            for(auto [v,eid]:g[u]){
                ll nd=d+edges[eid].w;
                if(nd<dist[v]){dist[v]=nd;pq.push({nd,v});}
            }
        }
        ll ans=INF;
        for(auto &c:cycles){
            if(c.len<worm) continue;
            ll md=INF;
            for(int v:c.vs) md=min(md,dist[v]);
            if(md<INF) ans=min(ans,c.len+2*md);
        }
        cout<<(ans==INF?-1:ans)<<'\n';
    }
}