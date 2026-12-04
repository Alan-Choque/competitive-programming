/**
 * Author: Alan Choque / lounger
 * Task: L. Gluing Pictures
 * Date: 7/13/2026 5:02:57 PM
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

struct SuffixAutomaton{
    struct State{
        int len = 0, link = -1;
        array<int, 26> next;
        State(){next.fill(-1);}
    };
    vector<State> st;
    int last = 0;
    SuffixAutomaton(int n){
        st.reserve(2*n + 1);
        st.pb(State());
        last = 0;
    }

    void sa_extend(char ch){
        int c = ch - 'A';
        int cur = SIZE(st);
        st.pb(State());
        st[cur].len = st[last].len + 1;
        int p = last;
        while(p != -1 && st[p].next[c] == -1){
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if(p == -1){
            st[cur].link = 0;
        }else{
            int q = st[p].next[c];
            if(st[p].len + 1 == st[q].len){
                st[cur].link = q;
            }else{
                int clone = SIZE(st);
                st.pb(st[q]);
                st[clone].len = st[p].len + 1;
                while(p != -1 && st[p].next[c] == q){
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    SuffixAutomaton sam(SIZE(s));
    for(char c : s){
        sam.sa_extend(c);
    }
    int q;
    cin >> q;
    while(q--){
        string p;
        cin >> p;
        int pz = 1, estado = 0;
        bool ok = true;
        for(char ch : p){
            int c = ch - 'A';
            if(sam.st[estado].next[c] != -1){
                estado = sam.st[estado].next[c];
            }else{
                pz++;
                estado = 0;
                if(sam.st[0].next[c] == -1){
                    ok = false;
                    break;
                }
                estado = sam.st[0].next[c];
            }
        }
        cout << (ok ? pz : -1) << endl;
    }

}

