#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    string s;
    cin >> s;
    int n = s.length();
    int ct = 0, cp = 0, ca = 0, cu = 0;;
    for(int i = 0 ; i < n; i++){
        if(s[i] == 'T') ct++;
        else if(s[i] == 'P') cp++;
        else if(s[i] == 'A' || s[i] == 'U') ca++;
    }
    int res = min(min(ct, cp), ca);
    cout << res << endl;
    return 0;
}