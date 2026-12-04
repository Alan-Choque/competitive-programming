/**
 * Author: Alan Choque / lounger
 * Task: C. Fox And Names
 * Date: 7/1/2026 5:22:55 PM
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
    int n;
    cin >> n;
    vector<string> nombres(n);
    in(nombres);
    vvi grafo(26);
    vi ind(26, 0);
    bool posible = true;
    fore(i, n - 1){
        string s1= nombres[i];
        string s2 = nombres[i + 1];
        int j = 0;
        while(j < SIZE(s1) && j < SIZE(s2) && s1[j] == s2[j]){
            j++;
        }
        if(j == SIZE(s1) || j == SIZE(s2)){
            if(SIZE(s1) > SIZE(s2)){
                posible = false;
            }
        }else{
            int u = s1[j] - 'a';
            int v = s2[j] - 'a';
            grafo[u].pb(v);
            ind[v]++;
        }
    }
    if(!posible){
        cout << "Impossible\n";
        return 0;
    }
    queue<int> q;
    fore(i, 26){
        if(ind[i] == 0){
            q.push(i);
        }
    }
    string res = "";
    while(!q.empty()){
        int u = q.front();
        q.pop();
        res += (char)(u + 'a');
        for(int v : grafo[u]){
            ind[v]--;
            if(ind[v] == 0){
                q.push(v);
            }
        }
    }
    if(SIZE(res) == 26){
        cout << res << '\n';
    }else{
        cout << "Impossible\n";
    }

}
