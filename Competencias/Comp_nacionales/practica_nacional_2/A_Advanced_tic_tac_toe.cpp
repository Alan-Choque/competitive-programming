
// // #include <bits/stdc++.h>
// // using namespace std;

// // static const int WIN_MASKS[8] = {
// //     (1<<0)|(1<<1)|(1<<2), // filas
// //     (1<<3)|(1<<4)|(1<<5),
// //     (1<<6)|(1<<7)|(1<<8),
// //     (1<<0)|(1<<3)|(1<<6), // columnas
// //     (1<<1)|(1<<4)|(1<<7),
// //     (1<<2)|(1<<5)|(1<<8),
// //     (1<<0)|(1<<4)|(1<<8), // diagonales
// //     (1<<2)|(1<<4)|(1<<6)
// // };

// // struct Key {
// //     uint16_t xmask;
// //     uint16_t omask;
// //     uint8_t turn; // 0 = X, 1 = O
// //     bool operator==(Key const& o) const {
// //         return xmask==o.xmask && omask==o.omask && turn==o.turn;
// //     }
// // };

// // struct KeyHash {
// //     size_t operator()(Key const& k) const noexcept {
// //         return ( (size_t)k.xmask<<17 ) ^ ( (size_t)k.omask<<1 ) ^ k.turn;
// //     }
// // };

// // inline int winner(uint16_t xmask, uint16_t omask){
// //     for(int m: WIN_MASKS){
// //         if( (xmask & m) == m ) return 1;  // X
// //         if( (omask & m) == m ) return -1; // O
// //     }
// //     return 0;
// // }

// // int N;
// // vector<pair<int,int>> edgesAB;
// // uint16_t prereq[9]; // bitmask de requisitos para cada casilla b

// // unordered_map<Key,int,KeyHash> memo;

// // // retorna 1 si gana X, -1 si gana O, 0 si es empate, asumiendo juego óptimo desde este estado.
// // int solve_rec(uint16_t xmask, uint16_t omask, int turn){
// //     int w = winner(xmask, omask);
// //     if(w!=0) return w;
// //     uint16_t occ = xmask | omask;

// //     Key key{ xmask, omask, (uint8_t)turn };
// //     auto it = memo.find(key);
// //     if(it!=memo.end()) return it->second;

// //     bool anyMove = false;
// //     int best = (turn==0 ? -2 : 2); // X maximiza -> inicia muy bajo; O minimiza -> inicia muy alto

// //     for(int b=0;b<9;++b){
// //         if( (occ>>b)&1 ) continue; // ocupado
// //         // chequear requisitos para b
// //         if( ( (occ) & prereq[b]) != prereq[b]) continue; // no habilitado aún
// //         anyMove = true;
// //         if(turn==0){
// //             int res = solve_rec( (uint16_t)(xmask | (1u<<b)), omask, 1);
// //             if(res==1){ best = 1; break; } // X puede forzar victoria
// //             if(res==0) best = max(best, 0);
// //             if(res==-1 && best<0) best = -1;
// //         }else{
// //             int res = solve_rec( xmask, (uint16_t)(omask | (1u<<b)), 0);
// //             if(res==-1){ best = -1; break; } // O puede forzar victoria
// //             if(res==0) best = min(best, 0);
// //             if(res==1 && best>0) best = 1;
// //         }
// //     }

// //     int ans;
// //     if(!anyMove) ans = 0; // empate por no haber jugadas
// //     else{
// //         if(turn==0){
// //             // Si X no encontró victoria y puede empatar, toma empate; si no, pierde.
// //             ans = (best==1?1:(best==0?0:-1));
// //         }else{
// //             ans = (best==-1?-1:(best==0?0:1));
// //         }
// //     }
// //     memo.emplace(key, ans);
// //     return ans;
// // }

// // int main(){
// //     ios::sync_with_stdio(false);
// //     cin.tie(nullptr);
// //     cin>>N;
// //     edgesAB.reserve(N);
// //     for(int i=0;i<9;++i) prereq[i]=0;
// //     for(int i=0;i<N;++i){
// //         int A,B; cin>>A>>B; --A; --B;
// //         // Para jugar B, A debe estar ocupado:
// //         if(A>=0 && A<9 && B>=0 && B<9){
// //             prereq[B] |= (1u<<A);
// //         }
// //     }
// //     int res = solve_rec(0,0,0);
// //     if(res==1) cout<<"X\n";
// //     else if(res==-1) cout<<"O\n";
// //     else cout<<"E\n";
// //     return 0;
// // }

// #include <bits/stdc++.h>
// using namespace std;

// static const int WIN_MASKS[8] = {
//     (1<<0)|(1<<1)|(1<<2), // filas
//     (1<<3)|(1<<4)|(1<<5),
//     (1<<6)|(1<<7)|(1<<8),
//     (1<<0)|(1<<3)|(1<<6), // columnas
//     (1<<1)|(1<<4)|(1<<7),
//     (1<<2)|(1<<5)|(1<<8),
//     (1<<0)|(1<<4)|(1<<8), // diagonales
//     (1<<2)|(1<<4)|(1<<6)
// };

// struct Key {
//     uint16_t xmask;
//     uint16_t omask;
//     uint8_t turn; // 0 = X, 1 = O
//     bool operator==(Key const& o) const {
//         return xmask==o.xmask && omask==o.omask && turn==o.turn;
//     }
// };

// struct KeyHash {
//     size_t operator()(Key const& k) const noexcept {
//         return ( (size_t)k.xmask<<17 ) ^ ( (size_t)k.omask<<1 ) ^ k.turn;
//     }
// };

// inline int winner(uint16_t xmask, uint16_t omask){
//     for(int m: WIN_MASKS){
//         if( (xmask & m) == m ) return 1;  // X
//         if( (omask & m) == m ) return -1; // O
//     }
//     return 0;
// }

// int N;
// vector<pair<int,int>> edgesAB;
// uint16_t prereq[9]; // bitmask de requisitos para cada casilla b

// unordered_map<Key,int,KeyHash> memo;

// // retorna 1 si gana X, -1 si gana O, 0 si es empate, asumiendo juego óptimo desde este estado.
// int solve_rec(uint16_t xmask, uint16_t omask, int turn){
//     int w = winner(xmask, omask);
//     if(w!=0) return w;
//     uint16_t occ = xmask | omask;

//     Key key{ xmask, omask, (uint8_t)turn };
//     auto it = memo.find(key);
//     if(it!=memo.end()) return it->second;

//     bool anyMove = false;
//     int best = (turn==0 ? -2 : 2); // X maximiza -> inicia muy bajo; O minimiza -> inicia muy alto

//     for(int b=0;b<9;++b){
//         if( (occ>>b)&1 ) continue; // ocupado
//         // chequear requisitos para b
//         if( ( (occ) & prereq[b]) != prereq[b]) continue; // no habilitado aún
//         anyMove = true;
//         if(turn==0){
//             int res = solve_rec( (uint16_t)(xmask | (1u<<b)), omask, 1);
//             if(res==1){ best = 1; break; } // X puede forzar victoria
//             if(res==0) best = max(best, 0);
//             if(res==-1 && best<0) best = -1;
//         }else{
//             int res = solve_rec( xmask, (uint16_t)(omask | (1u<<b)), 0);
//             if(res==-1){ best = -1; break; } // O puede forzar victoria
//             if(res==0) best = min(best, 0);
//             if(res==1 && best>0) best = 1;
//         }
//     }

//     int ans;
//     if(!anyMove) ans = 0; // empate por no haber jugadas
//     else{
//         if(turn==0){
//             // Si X no encontró victoria y puede empatar, toma empate; si no, pierde.
//             ans = (best==1?1:(best==0?0:-1));
//         }else{
//             ans = (best==-1?-1:(best==0?0:1));
//         }
//     }
//     memo.emplace(key, ans);
//     return ans;
// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     cin>>N;
//     edgesAB.reserve(N);
//     for(int i=0;i<9;++i) prereq[i]=0;
//     for(int i=0;i<N;++i){
//         int A,B; cin>>A>>B; --A; --B;
//         // Para jugar B, A debe estar ocupado:
//         if(A>=0 && A<9 && B>=0 && B<9){
//             prereq[B] |= (1u<<A);
//         }
//     }
//     int res = solve_rec(0,0,0);
//     if(res==1) cout<<"X\n";
//     else if(res==-1) cout<<"O\n";
//     else cout<<"E\n";
//     return 0;
// }
// #include <bits/stdc++.h>
// using namespace std;
// int W[8] = {
//     (1<<0)|(1<<1)|(1<<2),
//     (1<<3)|(1<<4)|(1<<5),
//     (1<<6)|(1<<7)|(1<<8),
//     (1<<0)|(1<<3)|(1<<6),
//     (1<<1)|(1<<4)|(1<<7),
//     (1<<2)|(1<<5)|(1<<8),
//     (1<<0)|(1<<4)|(1<<8),
//     (1<<2)|(1<<4)|(1<<6)
// };

// int ganador(int xmask, int omask){
//     for(int i=0;i<8;i++){
//         if( (xmask & W[i]) == W[i] ) return 1;
//         if( (omask & W[i]) == W[i] ) return -1;
//     }
//     return 0;
// }

// int main(){
//     ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

//     int N;
//     if(!(cin>>N)) return 0;

//     vector<int> raw;
//     raw.reserve(N);
//     for(int i=0;i<N;i++){
//         int A,B; cin>>A>>B;
//         --A; --B; // a 0..8
//         if(A>=0 && A<9 && B>=0 && B<9){
//             raw.push_back(A*9 + B);
//         }
//     }
//     sort(raw.begin(), raw.end());
//     raw.erase(unique(raw.begin(), raw.end()), raw.end());

//     int dep[9][9]; memset(dep, 0, sizeof(dep));
//     for(int code: raw){
//         int a = code/9, b = code%9;
//         dep[a][b] = 1;
//     }

//     int indeg[9]; memset(indeg, 0, sizeof(indeg));
//     for(int a=0;a<9;a++)
//         for(int b=0;b<9;b++)
//             if(dep[a][b]) indeg[b]++;

//     int tdeg[9]; memcpy(tdeg, indeg, sizeof(indeg));
//     int popped[9]; memset(popped, 0, sizeof(popped));
//     queue<int> q;

//     for(int i=0;i<9;i++) if(tdeg[i]==0) q.push(i);
//     while(!q.empty()){
//         int u = q.front(); q.pop();
//         popped[u] = 1;
//         for(int v=0; v<9; v++){
//             if(dep[u][v]){
//                 tdeg[v]--;
//                 if(tdeg[v]==0) q.push(v);
//             }
//         }
//     }

//     int en_ciclo[9]; memset(en_ciclo, 0, sizeof(en_ciclo));
//     for(int i=0;i<9;i++){
//         if(!popped[i] || dep[i][i]) en_ciclo[i]=1;
//     }

//     int prohibido[9]; memset(prohibido, 0, sizeof(prohibido));
//     queue<int> q2;
//     for(int i=0;i<9;i++) if(en_ciclo[i]){ prohibido[i]=1; q2.push(i); }
//     while(!q2.empty()){
//         int u = q2.front(); q2.pop();
//         for(int v=0; v<9; v++){
//             if(dep[u][v] && !prohibido[v]){
//                 prohibido[v]=1;
//                 q2.push(v);
//             }
//         }
//     }
//     int allowed[9]; for(int i=0;i<9;i++) allowed[i] = (prohibido[i]?0:1);


//     int pre[9]; for(int b=0;b<9;b++){ pre[b]=0; if(!allowed[b]) continue;
//         for(int a=0;a<9;a++) if(allowed[a] && dep[a][b]) pre[b] |= (1<<a);
//     }


//     unordered_map<int,int> id; id.reserve(50000);

//     vector<int> VX;  
//     vector<int> VO;   
//     vector<int> VT; 
//     vector< vector<int> > OUT, IN;
//     vector<int> DEG;   
//     vector<int> RES;   
//     vector<int> REM;  
//     vector<char> HASDRAW; 

//     auto get_id = [&](int x, int o, int t)->int{
//         int key = (x<<10) | (o<<1) | t;
//         auto it = id.find(key);
//         if(it!=id.end()) return it->second;
//         int idx = (int)VX.size();
//         id.emplace(key, idx);
//         VX.push_back(x);
//         VO.push_back(o);
//         VT.push_back(t);
//         OUT.push_back(vector<int>());
//         IN.push_back(vector<int>());
//         DEG.push_back(0);
//         RES.push_back(2);
//         REM.push_back(0);
//         HASDRAW.push_back(0);
//         return idx;
//     };


//     queue<int> build;
//     int S = get_id(0,0,0);
//     build.push(S);

//     while(!build.empty()){
//         int u = build.front(); build.pop();
//         if(RES[u]!=2) continue; 

//         int w = ganador(VX[u], VO[u]);
//         if(w!=0){
//             RES[u] = w;
//             continue;
//         }
//         int occ = VX[u] | VO[u];
//         bool any = false;
//         for(int b=0;b<9;b++){
//             if(!allowed[b]) continue;
//             if( (occ>>b)&1 ) continue;
//             if( (occ & pre[b]) != pre[b] ) continue; 
//             any = true;
//             int nx = VX[u], no = VO[u];
//             if(VT[u]==0) nx |= (1<<b);
//             else         no |= (1<<b);
//             int v = get_id(nx, no, 1 - VT[u]);
//             OUT[u].push_back(v);
//             if(DEG.size() == (int)VX.size()){ /* nada */ }
//             if(RES[v]==2 && (int)OUT[v].size()==0) build.push(v);
//         }
//         DEG[u] = (int)OUT[u].size();
//         if(!any && w==0){
//             RES[u] = 0; 
//         }
//     }

//     deque<int> dq;
//     int total = (int)VX.size();
//     for(int u=0; u<total; u++){
//         REM[u] = DEG[u];
//         if(RES[u]!=2) dq.push_back(u);
//     }

//     while(!dq.empty()){
//         int v = dq.front(); dq.pop_front();
//         int rv = RES[v];
//         for(int i=0;i<(int)IN[v].size();i++){
//             int u = IN[v][i];
//             if(RES[u]!=2) continue; 

//             if(VT[u]==0){ 
//                 if(rv==1){ RES[u]=1; dq.push_back(u); continue; } 
//                 if(rv==0){ HASDRAW[u]=1; }
//             }else{        
//                 if(rv==-1){ RES[u]=-1; dq.push_back(u); continue; } 
//                 if(rv==0){ HASDRAW[u]=1; }
//             }

//             REM[u]--;
//             if(RES[u]==2 && REM[u]==0){
//                 if(HASDRAW[u]){ RES[u]=0; dq.push_back(u); }
//                 else{
//                     RES[u] = (VT[u]==0 ? -1 : 1); 
//                     dq.push_back(u);
//                 }
//             }
//         }
//     }

//     int ans = RES[S];
//     if(ans==2) ans = 0; 

//     if(ans==1) cout<<"X\n";
//     else if(ans==-1) cout<<"O\n";
//     else cout<<"E\n";

//     return 0;
// }
#include <bits/stdc++.h>
using namespace std;

int dep[10][10]; // restricciones A->B
int winlines[8][3] = {
    {0,1,2},{3,4,5},{6,7,8}, // filas
    {0,3,6},{1,4,7},{2,5,8}, // columnas
    {0,4,8},{2,4,6}           // diagonales
};

int memo[20000]; // memorización estados
// 3^9 = 19683 estados posibles

// Chequear si alguien ganó
int checkWin(vector<int> &board){
    for(int i=0;i<8;i++){
        int a=board[winlines[i][0]];
        if(a!=0 && a==board[winlines[i][1]] && a==board[winlines[i][2]])
            return a;
    }
    return 0;
}

// Codificar tablero en base 3
int encode(vector<int> &b){
    int val=0, pow=1;
    for(int i=0;i<9;i++){
        val += b[i]*pow;
        pow *= 3;
    }
    return val;
}

// DFS minimax
int solve(vector<int> &board,int turn){
    int code=encode(board);
    if(memo[code]!=-1) return memo[code];
    int winner=checkWin(board);
    if(winner) return memo[code]=winner;

    // probar jugadas
    bool any=false;
    bool canDraw=false;
    for(int i=0;i<9;i++){
        if(board[i]!=0) continue; // ocupado
        // chequear si i esta bloqueada
        bool blocked=false;
        for(int a=0;a<9;a++) if(dep[a+1][i+1] && board[a]==0) blocked=true;
        if(blocked) continue;

        any=true;
        board[i]=turn;
        int res=solve(board,3-turn);
        board[i]=0;

        if(res==turn) return memo[code]=turn;
        if(res==0) canDraw=true;
    }
    if(!any) return memo[code]=0;
    if(canDraw) return memo[code]=0;
    return memo[code]=3-turn;
}

int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int N; cin>>N;
    for(int i=0;i<N;i++){
        int A,B; cin>>A>>B;
        dep[A][B]=1;
    }
    memset(memo,-1,sizeof(memo));
    vector<int> board(9,0);
    int ans=solve(board,1);
    if(ans==1) cout<<"X\n";
    else if(ans==2) cout<<"O\n";
    else cout<<"E\n";
}
