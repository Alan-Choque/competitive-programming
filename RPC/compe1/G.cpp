#include<bits/stdc++.h>

using namespace std;

int main(){
    map<char, int> paginas = {{'A', 1}, {'B', 3}, {'C', 5}, {'D', 7}, {'E', 9}, {'F', 11}, {'G', 13}, {'H', 15}, {'I', 17}, {'J', 19}, {'K', 21}, {'L', 23}, {'M', 25}};
    string s;
    cin >> s;
    if (paginas.count(s[0])) { 
        cout << paginas[s[0]] << endl;
    }
}