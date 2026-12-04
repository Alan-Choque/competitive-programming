#include<bits/stdc++.h>

using namespace std;
int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    string n;
    cin >> n;
    int s = 0;
    string word = "TAP";
    for(int i = 0; i < n.size(); i++){
        if(s < word.size() && n[i] == word[s]){
            s++;
        }
    }
    if(s == word.size()){
        cout << "S" << endl;
    }
    else{
        cout << "N" << endl;
    }
}