#include<bits/stdc++.h>

using namespace std;

int centavos(string s){
    int ent = 0;
    int i = 0;
    while(s[i] != '.'){
        ent = ent * 10 + (s[i] - '0');
        i++;
    }
    return ent * 100 + (s[i + 1] - '0') * 10 + (s[i + 2] - '0');
}
int main(){
    int n;
    cin >> n;
    while(n--){
        string t;
        cin >> t;
        long long x = centavos(t);
        if(x % 3 == 2) cout << "IMPOSSIBLE\n";
        else cout << "VALID\n";
    }
    
}
