/**
 * Author: Alan Choque / zoryn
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

int esPali(const string& s){
    int n = SIZE(s);
    if(n == 0) return 0;
    int maxLen = 1;
    fore(i, n){
        int l = i, r = i;
        while(l >= 0 && r < n && s[l] == s[r]){
            maxLen = max(maxLen, r - l + 1);
            l--, r++;
        }
        l = i, r = i + 1;
        while(l >= 0 && r < n && s[l] == s[r]){
            maxLen = max(maxLen, r - l + 1);
            l--, r++;
        }
    }
    return maxLen;
}

int mayorPali(string s){
    int n = SIZE(s);
    int maxO = esPali(s);
    fore(i, n){
        for(int j = i + 1; j < n; j++){
            if(s[i] == s[j]) continue;
            swap(s[i], s[j]);
            maxO = max(maxO, esPali(s));
            swap(s[i], s[j]);
        }
    }
    return maxO;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    cout << mayorPali(s) << endl;

}   
