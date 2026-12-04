#include<bits/stdc++.h>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    while(cin >> n){
        vector<string> v(n);
        for(int i = 0; i < n; i++){
            cin >> v[i];
        }
        int c = 0;
        sort(v.begin(), v.end());
        string com = v[0];
        for(int i = 1; i < n; i++){
            for(int j = 0; j < com.size(); j++){
                if(com[j] == v[i][j]){
                    // cout << v[0][j] << " : " << v[i][j] << endl;
                    c++;
                }else{
                    break;
                }
            }
            com = v[i];
        }
        cout << c << endl;
    }
    return 0;
}