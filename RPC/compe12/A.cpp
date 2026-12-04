/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define pb push_back
#define mp make_pair
#define ff first
#define ss second
#define vi vector<int>
#define vl vector<ll>
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vii vector<pii>
#define vll vector<pll>
#define vvi vector<vi>
#define vvl vector<vl>
#define in(v) for(auto &i : v) cin >> i;
#define out(v) for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

struct DSU{
    vi p,tam;
    DSU(int n){
        p.resize(n);
        tam.resize(n,1);
        iota(p.begin(),p.end(),0);
    }
    int find(int x){
        if(p[x]==x) return x;
        return p[x]=find(p[x]);
    }
    bool unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a==b) return false;
        if(tam[a]<tam[b]) swap(a,b);
        p[b]=a;
        tam[a]+=tam[b];
        return true;
    }
};


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    DSU dsu(n);
    map<int, int>mx, my;
    int res = n;
    fore(i, n){
        int x, y;
        cin >> x >> y;
        if(mx.count(x)){
            if(dsu.unite(i, mx[x])) res--;
        }else{
            mx[x] = i;
        }
        if(my.count(y)){
            if(dsu.unite(i, my[y])) res--;
        }
        else my[y]=i;
    }
    cout << res - 1 << '\n';
}
