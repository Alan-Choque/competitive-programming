/**
 * Author: Alan Choque / lounger
 * Task: O. Distinctness
 * Date: 7/13/2026 4:35:19 PM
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
        int len, link = -1;
        array<int, 26> next;
        State(){next.fill(-1);}
    };
    vector<State> st;
    int last = 0;
    SuffixAutomaton(int n){
        st.reserve(2*n);
        st.pb(State());
    }

    ll sa_extend(char ch){
        int c = ch - 'a';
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
        return (st[cur].len - st[st[cur].link].len);
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    SuffixAutomaton sam(SIZE(s));
    ll res = 0;
    fore(i, SIZE(s)){
        res += sam.sa_extend(s[i]);
        cout << res << endl;
    }
}
