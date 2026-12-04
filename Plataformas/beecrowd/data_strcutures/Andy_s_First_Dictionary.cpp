#include<bits/stdc++.h>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    string n;
    set<string> s;
    while(getline(cin, n)){
        string hol ="";
        for(int i = 0 ; i < n.size() ; i++){
            if(tolower(n[i]) >= 97  && tolower(n[i]) <= 122){
                hol += tolower(n[i]);
            }else{
                if(hol != ""){
                    s.insert(hol);
                    hol = "";
                }
            }
        }
        if (hol != "") {
            s.insert(hol);
        }
    }
    for(set<string>::iterator it = s.begin(); it != s.end(); it++){
        cout << *it << endl;
    }
    return 0;
}