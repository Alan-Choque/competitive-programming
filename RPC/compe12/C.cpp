/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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

int sol(){
    int n;
    cin >> n;
    string s;
    cin >> s;
    int an = s.find("#");
    int num = 1;
    for(int i = 1; i < n; i++){
        cin >> s;
        int pos = s.find('#');
        num *= 2;
        if(pos < an){
            num++;
        }
        an = pos;
    }
    return num;
}

int main(){
    int a = sol();
    int b = sol();
    int n = a + b;
    int pos = 0;
    vi v;
    v.pb(pos);
    while(n > 1){
        if(n % 2== 0){
            pos--;
        }else{
            pos++;
        }
        v.pb(pos);
        n/=2;
    }
    int mini = *min_element(all(v));
    int maxi = *max_element(all(v));
    cout << SIZE(v) << '\n';
    for(int i = SIZE(v)-1; i >= 0; i--){
        string s(maxi - mini+1, '.');
        s[v[i]-mini]='#';
        cout << s << '\n';
    }
}

