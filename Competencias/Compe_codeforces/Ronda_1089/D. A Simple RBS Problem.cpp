/**
 * Author: Alan Choque / zoryn
 * Task: D. A Simple RBS Problem
 * Date: 3/29/2026 11:57:22 AM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        string s1, s2;
        cin >> s1 >> s2;
        auto canon = [&](string& str){
            int tam = str.length();
            vi match(tam);
            vi st;
            fore(i, tam){
                if(str[i] == '('){
                    st.pb(i);
                }else{
                    match[st.back()] = i;
                    match[i] = st.back();
                    st.pop_back();
                }
            }
            string it = "";
            auto construir = [&](auto& mismo, int l, int r) -> void{
                if(l > r) return;
                int comps = 0;
                int actual = l;
                while(actual <= r){
                    actual = match[actual] + 1;
                    comps++;
                }
                if(comps == 1){
                    it += '(';
                    mismo(mismo, l + 1, r - 1);
                    it += ')';
                }else{
                    int L = 0;
                    for(int i = l; i < r; i++){
                        if(str[i] == '(' && str[i + 1] == ')') L++;
                    }
                    int I = (r - l + 1) / 2 - L;
                    fore(i, L - 1) it += "()";
                    fore(i, I) it += '(';
                    it += "()";
                    fore(i, I) {
                        it += ')';
                    }
                }
            };
            construir(construir, 0, tam - 1);
            return it;
        };
        if(canon(s1) == canon(s2)) cout << "YES\n";
        else cout << "NO\n";
    }
}
