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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        priority_queue<int> cA, cB;
        fore(i, n){
            int val; cin >> val; cA.push(val);
        }
        fore(i, m){
            int val; cin >> val; cB.push(val);
        }
        int turno = 0; 
        while(!cA.empty() && !cB.empty()){
            if(turno == 0){
                int atq = cA.top();
                int vic = cB.top();
                cB.pop();
                if(vic > atq){
                    vic -= atq;
                    cB.push(vic);
                }
            } else {
                int atq = cB.top();
                int vic = cA.top();
                cA.pop();
                if(vic > atq){
                    vic -= atq;
                    cA.push(vic);
                }
            }
            turno = 1 - turno;
        }
        if(cB.empty()) cout << "Alice\n";
        else cout << "Bob\n";
    }
    return 0;
}