/**
 * Author: Alan Choque / lounger
 * Task: M. Smart Password Validation
 * Date: 06/13/2026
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

map<char,char> L, R, up, down;

pair<char,int> tecla(char c){
    if(isalpha((unsigned char)c)){
        return {(char)tolower(c), !!isupper((unsigned char)c)};
    }
    if(down.count(c)){
        return {down[c], 1};
    }
    return {c, 0};
}

char pintar(char b, int sh, int caps){
    if('a' <= b && b <= 'z'){
        return (sh ^ caps) ? toupper(b) : b;
    }
    return sh ? up[b] : b;
}

string hacer(string s, int tipo, int caps){
    string r;
    for(char c : s){
        auto [b, sh] = tecla(c);
        if(tipo == 1 && L.count(b)) b = L[b];
        if(tipo == 2 && R.count(b)) b = R[b];
        r += pintar(b, sh, caps);
    }
    return r;
}

bool unoMas(string a, string b){
    if(SIZE(a) != SIZE(b) + 1) return false;
    int i = 0, j = 0, fallo = 0;
    while(i < SIZE(a) && j < SIZE(b)){
        if(a[i] == b[j]){
            i++;
            j++;
        }else{
            if(fallo) return false;
            fallo = 1;
            i++;
        }
    }
    return true;
}

bool casi(string a, string b){
    return a == b || unoMas(a, b) || unoMas(b, a);
}

int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    string filas[] = {
        "`1234567890-=",
        "qwertyuiop[]\\",
        "asdfghjkl;'",
        "zxcvbnm,./"
    };
    string izq = "`12345qwertasdfgzxcvb";
    string der = "67890-=yuiop[]\\hjkl;'nm,./";
    set<char> I(izq.begin(), izq.end());
    set<char> D(der.begin(), der.end());
    for(string fila : filas){
        for(int i = 0; i < SIZE(fila); i++){
            if(I.count(fila[i]) && i + 1 < SIZE(fila)){
                L[fila[i]] = fila[i + 1];
            }
            if(D.count(fila[i]) && i > 0){
                R[fila[i]] = fila[i - 1];
            }
        }
    }
    string a = "`1234567890-=[]\\;',./";
    string b = "~!@#$%^&*()_+{}|:\"<>?";
    for(int i = 0; i < (int)a.size(); i++){
        up[a[i]] = b[i];
        down[b[i]] = a[i];
    }
    string p;
    getline(cin, p);
    int n;
    cin >> n;
    string t;
    getline(cin, t);
    while(n--){
        getline(cin, t);
        bool ok = false;
        for(int caps = 0; caps <= 1; caps++){
            ok |= casi(t, hacer(p, 0, caps));
            ok |= (t == hacer(p, 1, caps));
            ok |= (t == hacer(p, 2, caps));
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}



