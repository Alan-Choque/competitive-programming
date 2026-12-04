/**
 * Author: Alan Choque / lounger
 * Task: Problem B - Perception-Aware Lossless Simplification of Million-Vertex 3D Meshes for Mobile Platforms
 * Date: 7/1/2026 1:41:40 AM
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
#define forei(i, a, b) for(int i = a; i < b; i++)
#define SIZE(v) ((int)v.size())

const double EPS = 1e-12;
const double NORMAL_DOT_LIMIT = 0.15;
const double FEATURE_DOT_LIMIT = 0.35;
const double FEATURE_VERTEX_DOT_LIMIT = 0.45;
const double SHORT_EDGE_RATIO = 0.03;

int V, F;
vector<double> getRatios(){
    if(V <= 10000) return {0.85, 0.80, 0.75, 0.70};
    if(V <= 50000) return {0.90, 0.85};
    if(V <= 200000) return {0.95};
    return {1.00};
}

struct Vec3{
    double x, y, z;
    Vec3(double _x = 0, double _y = 0, double _z = 0){
        x = _x;
        y = _y;
        z = _z;
    }
    Vec3 operator + (const Vec3 &o) const {
        return Vec3(x + o.x, y + o.y, z + o.z);
    }
    Vec3 operator - (const Vec3 &o) const {
        return Vec3(x - o.x, y - o.y, z - o.z);
    }
    Vec3 operator * (double k) const {
        return Vec3(x * k, y * k, z * k);
    }
    Vec3 operator / (double k) const{
        return Vec3(x / k, y / k, z / k);
    }
};

double dotp(Vec3 a, Vec3 b){
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 crossp(Vec3 a, Vec3 b){
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

double norm(Vec3 a){
    return sqrt(dotp(a, a));
}

bool goodPoint(Vec3 p){
    return isfinite(p.x) && isfinite(p.y) && isfinite(p.z);
}

struct Face{
    int a, b, c;
    bool alive;
    Face(int _a = 0, int _b = 0, int _c = 0){
        a = _a;
        b = _b;
        c = _c;
        alive = true;
    }
};

struct Quadric{
    double q[4][4];
    Quadric(){
        memset(q, 0, sizeof(q));
    }
    void addPlane(double a, double b, double c, double d){
        double p[4] = {a, b, c, d};
        fore(i, 4){
            fore(j, 4){
                q[i][j] += p[i] * p[j];
            }
        }
    }
    Quadric operator + (const Quadric &o) const{
        Quadric r;
        fore(i, 4){
            fore(j, 4){
                r.q[i][j] = q[i][j] + o.q[i][j];
            }
        }
        return r;
    }
    void operator += (const Quadric &o){
        fore(i, 4){
            fore(j, 4){
                q[i][j] += o.q[i][j];
            }
        }
    }
    double cost(Vec3 p) const{
        double v[4] = {p.x, p.y, p.z, 1.0};
        double ans = 0;
        fore(i, 4){
            fore(j, 4){
                ans += v[i] * q[i][j] * v[j];
            }
        }
        return ans;
    }
};

struct Item{
    double cost;
    int u, v;
    int vu, vv;
    bool operator < (const Item &o) const{
        return cost > o.cost;
    }
};

vector<Vec3> vert, originalVert;
vector<Face> faces, originalFaces;
vector<Quadric> Q;
vvi adj;
vector<bool> aliveVert;
vector<bool> protectVert;
vi ver;
int aliveCnt;
double bboxDiagonal;

double dist2(Vec3 a, Vec3 b){
    Vec3 d = a - b;
    return dotp(d, d);
}

double getBBoxDiagonal(){
    if(V == 0) return 1.0;
    Vec3 mn = originalVert[0];
    Vec3 mx = originalVert[0];
    for(int i = 1; i < V; i++){
        mn.x = min(mn.x, originalVert[i].x);
        mn.y = min(mn.y, originalVert[i].y);
        mn.z = min(mn.z, originalVert[i].z);
        mx.x = max(mx.x, originalVert[i].x);
        mx.y = max(mx.y, originalVert[i].y);
        mx.z = max(mx.z, originalVert[i].z);
    }
    double d = norm(mx - mn);
    if(d < EPS) d = 1.0;
    return d;
}

bool isShortEdge(int u, int v){
    double lim = SHORT_EDGE_RATIO * bboxDiagonal;
    return dist2(vert[u], vert[v]) <= lim * lim;
}

bool isDegenerate(int a, int b, int c){
    if(a == b || b == c || a == c) return true;
    Vec3 n = crossp(vert[b] - vert[a], vert[c] - vert[a]);
    return dotp(n, n) < EPS;
}

bool faceHas(const Face &f, int x){
    return f.a == x || f.b == x || f.c == x;
}

int thirdVertex(const Face &f, int u, int v){
    if(f.a != u && f.a != v) return f.a;
    if(f.b != u && f.b != v) return f.b;
    return f.c;
}

ll edgeKey(int a, int b){
    if(a > b) swap(a, b);
    return ((ll)a << 32) ^ (unsigned int)b;
}

ll faceKey(int a, int b, int c){
    vi x = {a, b, c};
    sort(all(x));
    ll h = 1469598103934665603LL;
    for(int y : x){
        h ^= y + 1000003;
        h *= 1099511628211LL;
    }
    return h;
}

bool solve3(double A[3][3], double B[3], Vec3 &ans){
    double m[3][4];
    fore(i, 3){
        fore(j, 3) m[i][j] = A[i][j];
        m[i][3] = B[i];
    }
    fore(col, 3){
        int piv = col;
        for(int i = col + 1; i < 3; i++){
            if(abs(m[i][col]) > abs(m[piv][col])) piv = i;
        }
        if(abs(m[piv][col]) < 1e-10) return false;
        fore(j, 4) swap(m[col][j], m[piv][j]);
        double div = m[col][col];
        for(int j = col; j < 4; j++) m[col][j] /= div;
        fore(i, 3){
            if(i == col) continue;
            double factor = m[i][col];
            for(int j = col; j < 4; j++){
                m[i][j] -= factor * m[col][j];
            }
        }
    }
    ans = Vec3(m[0][3], m[1][3], m[2][3]);
    return goodPoint(ans);
}

Vec3 getFaceNormal(const Face &f){
    Vec3 n = crossp(vert[f.b] - vert[f.a], vert[f.c] - vert[f.a]);
    double len = norm(n);
    if(len < EPS) return Vec3(0, 0, 0);
    return n / len;
}

Face replacedFace(Face f, int u, int v){
    if(f.a == v) f.a = u;
    if(f.b == v) f.b = u;
    if(f.c == v) f.c = u;
    return f;
}

bool sameSet(set<int> a, set<int> b){
    if(SIZE(a) != SIZE(b)) return false;
    auto it1 = a.begin();
    auto it2 = b.begin();
    while(it1 != a.end()){
        if(*it1 != *it2) return false;
        it1++;
        it2++;
    }
    return true;
}

vector<pair<double, Vec3>> getCandidates(int u, int v){
    Quadric S = Q[u] + Q[v];
    vector<Vec3> cand;
    double A[3][3];
    double B[3];
    fore(i, 3){
        fore(j, 3){
            A[i][j] = S.q[i][j];
        }
        B[i] = -S.q[i][3];
    }
    Vec3 opt;
    if(solve3(A, B, opt)){
        cand.pb(opt);
    }
    cand.pb((vert[u] + vert[v]) / 2.0);
    cand.pb(vert[u]);
    cand.pb(vert[v]);
    vector<pair<double, Vec3>> res;
    for(auto p : cand){
        if(!goodPoint(p)) continue;
        bool rep = false;
        for(auto it : res){
            Vec3 d = it.ss - p;
            if(dotp(d, d) < 1e-20){
                rep = true;
                break;
            }
        }
        if(!rep){
            res.pb({S.cost(p), p});
        }
    }
    sort(all(res), [](const pair<double, Vec3> &a, const pair<double, Vec3> &b){
        return a.ff < b.ff;
    });
    return res;
}

Item getCost(int u, int v){
    vector<pair<double, Vec3>> cand = getCandidates(u, v);
    Item it;
    it.u = u;
    it.v = v;
    it.vu = ver[u];
    it.vv = ver[v];
    it.cost = cand.empty() ? 1e100 : cand[0].ff;
    return it;
}

bool isSharpEdgeFromFaces(int f1, int f2){
    Vec3 n1 = getFaceNormal(faces[f1]);
    Vec3 n2 = getFaceNormal(faces[f2]);
    if(norm(n1) < EPS || norm(n2) < EPS) return true;
    double d = dotp(n1, n2);
    return d < FEATURE_DOT_LIMIT;
}

void buildProtectedVertices(){
    protectVert.assign(V, false);
    for(int u = 0; u < V; u++){
        vector<Vec3> ns;
        unordered_set<int> seen;
        for(int id : adj[u]){
            if(id < 0 || id >= SIZE(faces)) continue;
            if(!faces[id].alive) continue;
            if(seen.count(id)) continue;
            seen.insert(id);
            Vec3 n = getFaceNormal(faces[id]);
            if(norm(n) >= EPS) ns.pb(n);
        }
        for(int i = 0; i < SIZE(ns); i++){
            for(int j = i + 1; j < SIZE(ns); j++){
                if(dotp(ns[i], ns[j]) < FEATURE_VERTEX_DOT_LIMIT){
                    protectVert[u] = true;
                    break;
                }
            }
            if(protectVert[u]) break;
        }
    }
}

bool validCollapse(int u, int v, Vec3 p){
    if(!aliveVert[u] || !aliveVert[v]) return false;
    if(!goodPoint(p)) return false;
    vi ids;
    unordered_set<int> seen;
    for(int id : adj[u]){
        if(id >= 0 && id < SIZE(faces) && faces[id].alive && !seen.count(id)){
            seen.insert(id);
            ids.pb(id);
        }
    }
    for(int id : adj[v]){
        if(id >= 0 && id < SIZE(faces) && faces[id].alive && !seen.count(id)){
            seen.insert(id);
            ids.pb(id);
        }
    }
    int edgeFaces = 0;
    vi edgeFaceIds;
    set<int> edgeOpp;
    set<int> nu, nv;
    for(int id : ids){
        Face f = faces[id];
        if(faceHas(f, u)){
            if(f.a != u) nu.insert(f.a);
            if(f.b != u) nu.insert(f.b);
            if(f.c != u) nu.insert(f.c);
        }
        if(faceHas(f, v)){
            if(f.a != v) nv.insert(f.a);
            if(f.b != v) nv.insert(f.b);
            if(f.c != v) nv.insert(f.c);
        }
        if(faceHas(f, u) && faceHas(f, v)){
            edgeFaces++;
            edgeFaceIds.pb(id);
            edgeOpp.insert(thirdVertex(f, u, v));
        }
    }
    if(edgeFaces != 2) return false;
    if(SIZE(edgeOpp) != 2) return false;
    bool shortEdge = isShortEdge(u, v);
    if((protectVert[u] || protectVert[v]) && !shortEdge) return false;
    if(isSharpEdgeFromFaces(edgeFaceIds[0], edgeFaceIds[1]) && !shortEdge) return false;
    set<int> common;
    for(int x : nu){
        if(x == v) continue;
        if(nv.count(x) && x != u){
            common.insert(x);
        }
    }
    if(!sameSet(common, edgeOpp)) return false;
    unordered_set<ll> localFaces;
    for(int id : ids){
        Face oldf = faces[id];
        Face nf = replacedFace(oldf, u, v);
        if(isDegenerate(nf.a, nf.b, nf.c)){
            if(faceHas(oldf, u) && faceHas(oldf, v)) continue;
            return false;
        }
        ll fk = faceKey(nf.a, nf.b, nf.c);
        if(localFaces.count(fk)) return false;
        localFaces.insert(fk);
        Vec3 oldN = getFaceNormal(oldf);
        Vec3 oldU = vert[u];
        Vec3 oldV = vert[v];
        vert[u] = p;
        vert[v] = p;
        Vec3 newN = getFaceNormal(nf);
        vert[u] = oldU;
        vert[v] = oldV;
        if(norm(oldN) < EPS || norm(newN) < EPS) return false;
        double lim = shortEdge ? -0.05 : NORMAL_DOT_LIMIT;
        if(dotp(oldN, newN) < lim) return false;
    }
    return true;
}

bool chooseValidPoint(int u, int v, Vec3 &bestP){
    vector<pair<double, Vec3>> cand = getCandidates(u, v);
    for(auto it : cand){
        if(validCollapse(u, v, it.ss)){
            bestP = it.ss;
            return true;
        }
    }
    return false;
}

void cleanAdj(int u){
    vi nw;
    unordered_set<int> seen;

    for(int id : adj[u]){
        if(id < 0 || id >= SIZE(faces)) continue;
        if(!faces[id].alive) continue;
        if(!faceHas(faces[id], u)) continue;
        if(seen.count(id)) continue;

        seen.insert(id);
        nw.pb(id);
    }

    adj[u].swap(nw);
}

void collapseEdge(int u, int v, Vec3 p){
    vi ids;
    unordered_set<int> seen;
    for(int id : adj[u]){
        if(id >= 0 && id < SIZE(faces) && faces[id].alive && !seen.count(id)){
            seen.insert(id);
            ids.pb(id);
        }
    }
    for(int id : adj[v]){
        if(id >= 0 && id < SIZE(faces) && faces[id].alive && !seen.count(id)){
            seen.insert(id);
            ids.pb(id);
        }
    }
    vert[u] = p;
    Q[u] += Q[v];
    aliveVert[v] = false;
    aliveCnt--;
    ver[u]++;
    ver[v]++;
    for(int id : ids){
        if(!faces[id].alive) continue;
        if(faces[id].a == v) faces[id].a = u;
        if(faces[id].b == v) faces[id].b = u;
        if(faces[id].c == v) faces[id].c = u;
        if(isDegenerate(faces[id].a, faces[id].b, faces[id].c)){
            faces[id].alive = false;
        }else{
            adj[u].pb(id);
        }
    }
    cleanAdj(u);
}

bool validFinalMesh(vector<Vec3> &outV, vector<Face> &outF){
    outV.clear();
    outF.clear();
    vi used(V, 0);
    for(auto &f : faces){
        if(!f.alive) continue;
        if(!aliveVert[f.a] || !aliveVert[f.b] || !aliveVert[f.c]) return false;
        if(isDegenerate(f.a, f.b, f.c)) return false;
        used[f.a] = 1;
        used[f.b] = 1;
        used[f.c] = 1;
    }
    vi id(V, -1);
    for(int i = 0; i < V; i++){
        if(used[i]){
            id[i] = SIZE(outV);
            outV.pb(vert[i]);
        }
    }
    unordered_map<ll, int> edgeCnt;
    unordered_set<ll> faceSet;
    for(auto f : faces){
        if(!f.alive) continue;
        int a = id[f.a];
        int b = id[f.b];
        int c = id[f.c];
        if(a < 0 || b < 0 || c < 0) return false;
        if(a == b || b == c || a == c) return false;
        ll fk = faceKey(a, b, c);
        if(faceSet.count(fk)) return false;
        faceSet.insert(fk);
        outF.pb(Face(a, b, c));
        edgeCnt[edgeKey(a, b)]++;
        edgeCnt[edgeKey(b, c)]++;
        edgeCnt[edgeKey(c, a)]++;
    }
    for(auto it : edgeCnt){
        if(it.ss != 2) return false;
    }
    if(outV.empty() || outF.empty()) return false;
    return true;
}

void pushEdgesAround(int u, priority_queue<Item> &pq){
    unordered_set<int> neigh;
    for(int id : adj[u]){
        if(id < 0 || id >= SIZE(faces)) continue;
        if(!faces[id].alive) continue;
        Face f = faces[id];
        if(!faceHas(f, u)) continue;
        if(f.a != u && aliveVert[f.a]) neigh.insert(f.a);
        if(f.b != u && aliveVert[f.b]) neigh.insert(f.b);
        if(f.c != u && aliveVert[f.c]) neigh.insert(f.c);
    }
    for(int v : neigh){
        if(u == v) continue;
        pq.push(getCost(u, v));
    }
}

void buildInitialQuadrics(){
    Q.assign(V, Quadric());
    for(auto &f : faces){
        Vec3 p0 = vert[f.a];
        Vec3 p1 = vert[f.b];
        Vec3 p2 = vert[f.c];
        Vec3 n = crossp(p1 - p0, p2 - p0);
        double len = norm(n);
        if(len < EPS){
            f.alive = false;
            continue;
        }
        n = n / len;
        double a = n.x;
        double b = n.y;
        double c = n.z;
        double d = -dotp(n, p0);
        Q[f.a].addPlane(a, b, c, d);
        Q[f.b].addPlane(a, b, c, d);
        Q[f.c].addPlane(a, b, c, d);
    }
}

void buildInitialAdjAndPQ(priority_queue<Item> &pq){
    adj.assign(V, vi());
    fore(i, F){
        if(!faces[i].alive) continue;
        adj[faces[i].a].pb(i);
        adj[faces[i].b].pb(i);
        adj[faces[i].c].pb(i);
    }
    unordered_set<ll> edges;
    fore(i, F){
        if(!faces[i].alive) continue;
        int a = faces[i].a;
        int b = faces[i].b;
        int c = faces[i].c;
        edges.insert(edgeKey(a, b));
        edges.insert(edgeKey(b, c));
        edges.insert(edgeKey(a, c));
    }
    buildProtectedVertices();
    for(ll k : edges){
        int u = (int)(k >> 32);
        int v = (int)(k & 0xffffffff);
        if(u >= 0 && u < v && v >= 0 && v < V){
            pq.push(getCost(u, v));
        }
    }
}

void resetMesh(){
    vert = originalVert;
    faces = originalFaces;
    aliveVert.assign(V, true);
    ver.assign(V, 0);
    aliveCnt = V;
}

bool runAttempt(double ratio, vector<Vec3> &outV, vector<Face> &outF){
    resetMesh();
    buildInitialQuadrics();
    priority_queue<Item> pq;
    buildInitialAdjAndPQ(pq);
    int target = max(4, (int)(V * ratio));
    int collapses = 0;
    int pops = 0;
    int maxCollapses;
    if(V <= 10000) maxCollapses = V;
    else if(V <= 50000) maxCollapses = 15000;
    else if(V <= 200000) maxCollapses = 25000;
    else maxCollapses = 0;
    int maxPops = max(100000, maxCollapses * 80);
    while(aliveCnt > target && !pq.empty() && collapses < maxCollapses && pops < maxPops){
        pops++;
        Item cur = pq.top();
        pq.pop();
        int u = cur.u;
        int v = cur.v;
        if(u < 0 || u >= V || v < 0 || v >= V) continue;
        if(!aliveVert[u] || !aliveVert[v]) continue;
        if(cur.vu != ver[u] || cur.vv != ver[v]) continue;
        Vec3 p;
        if(!chooseValidPoint(u, v, p)) continue;
        collapseEdge(u, v, p);
        pushEdgesAround(u, pq);
        collapses++;
    }
    return validFinalMesh(outV, outF);
}

void buildOriginalOutput(vector<Vec3> &outV, vector<Face> &outF){
    outV = originalVert;
    outF = originalFaces;
}

void printMesh(vector<Vec3> &outV, vector<Face> &outF){
    cout << SIZE(outV) << " " << SIZE(outF) << '\n';
    cout << fixed << setprecision(10);
    for(auto &p : outV){
        cout << "v " << p.x << " " << p.y << " " << p.z << '\n';
    }
    for(auto &f : outF){
        cout << "f " << f.a + 1 << " " << f.b + 1 << " " << f.c + 1 << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> V >> F;
    vert.resize(V);
    faces.resize(F);
    originalVert.resize(V);
    originalFaces.resize(F);
    for(int  i = 0; i < V; i++){
        char ch;
        cin >> ch >> vert[i].x >> vert[i].y >> vert[i].z;
        originalVert[i] = vert[i];
    }
    for(int i = 0; i < F; i++) {
        char ch;
        int a, b, c;
        cin >> ch >> a >> b >> c;
        a--;
        b--;
        c--;
        faces[i] = Face(a, b, c);
        originalFaces[i] = Face(a, b, c);
    }
    bboxDiagonal = getBBoxDiagonal();
    if(V > 200000){
        vector<Vec3> outV;
        vector<Face> outF;
        buildOriginalOutput(outV, outF);
        printMesh(outV, outF);
        return 0;
    }
    vector<Vec3> bestV;
    vector<Face> bestF;
    buildOriginalOutput(bestV, bestF);
    vector<double> RATIOS = getRatios();
    for(double ratio : RATIOS){
        vector<Vec3> curV;
        vector<Face> curF;
        if(runAttempt(ratio, curV, curF)){
            if(SIZE(curV) < SIZE(bestV)){
                bestV = curV;
                bestF = curF;
            }
        }
    }
    printMesh(bestV, bestF);
   return 0;
}
