#include<bits/stdc++.h>


using namespace std;


int main(){
    int n;
    cin >> n;
    set<string> s;
    vector<string> a;
    cin.ignore();
    for(int i = 0; i < n; i++){
        string x;
        getline(cin, x);
        s.insert(x);
    }
    cout << s.size() << endl;
}
