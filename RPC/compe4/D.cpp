#include<bits/stdc++.h>

using namespace std;

struct punto{
    int x, y;
};

__int128 dist2(punto a, punto b){
    __int128 dx = (__int128)a.x - b.x;
    __int128 dy = (__int128)a.y - b.y;
    return dx * dx + dy * dy;
}

long double dist(punto a, punto b){
    long double dx = (long double)a.x - b.x;
    long double dy = (long double)a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}
int main(){
    int N;
    cin >> N;
    vector<punto> p(N);
    for(auto &i : p){
        cin >> i.x >> i.y;
    }
    int a = 0;
    for(int i = 1; i < N; i++){
        if(dist2(p[0], p[i]) > dist2(p[0], p[a])){
            a = i;
        }
    }
    int b = a;
    for(int i = 0; i < N; i++){
        if(dist2(p[a], p[i]) > dist2(p[a], p[b])){
            b = i;
        }
    }
    punto ini = p[a];
    sort(p.begin(), p.end(), [&](punto &u, punto &v){
            return dist2(ini, u) < dist2(ini, v);
            });
    long double res = 0;
    for(int i = 0; i + 1 < N; i++){
        res += dist(p[i], p[i + 1]);
    }
    cout << fixed << setprecision(15) << res << endl;
    return 0;
}
