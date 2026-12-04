#include<bits/stdc++.h>
using namespace std;
bool compare(string a, string b){
    return a.size() > b.size();
}
int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    cin.ignore();
    while(n--){
        vector<string> v;
        string s, hola = "";
        getline(cin, s);
        for(int i = 0; i < s.size(); i++){
            if(s[i] >= 65 && s[i] <= 90 || s[i] >= 97 && s[i] <= 122){
                hola += s[i];
            }else{
                if(hola != ""){
                    v.push_back(hola);
                    hola = "";
                }
            }
        }
        if(hola != ""){
            v.push_back(hola);
        }
        stable_sort(v.begin(), v.end(), compare);
        for(int i = 0;  i < v.size(); i++){
            cout << v[i] << (i == v.size() - 1 ? "" : " ");
        }
        cout << endl;
    }
    return 0;
}
