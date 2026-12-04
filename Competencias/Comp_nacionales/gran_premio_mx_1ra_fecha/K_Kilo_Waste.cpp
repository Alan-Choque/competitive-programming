#include<bits/stdc++.h>
using namespace std;

int main(){
    int n, a;
    cin >> n >> a;
    vector<int> v(a);
    for(int i = 0; i < a; i++) cin >> v[i];
    sort(v.begin(), v.end());
    while(n--){
        int c,res = 1000;
        cin >> c;
        for(int i = 0; i < a; i++){
            if(c > v[i]){
                res = min(res, c%v[i]);
            }else{
                res = min(res, v[i] - c);
            }
        }
        cout << res << endl;
        // if(res == 1000) cout << v[0] - c << endl;
        // else cout << res << endl;
    }
}