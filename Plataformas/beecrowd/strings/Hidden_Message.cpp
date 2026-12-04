#include<bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    cin.ignore();
    while(n--){
        string s;
        getline(cin , s);
        string t = "";
        int n = s.size();
        bool flag = true;
        for(int i  = 0 ; i < n; i++){
            if(flag && s[i] != ' '){
                t += s[i];
                flag = false;
            }else if(!flag && s[i] == ' '){
                flag = true;
            }
        }
        cout << t << endl;
    }
    return 0;
}