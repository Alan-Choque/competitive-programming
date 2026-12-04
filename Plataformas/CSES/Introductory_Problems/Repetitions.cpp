#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    string n;
    cin >> n;
    int x = n.length();
    int  c = 1, ans;
    for(int i = 0; i < x- 1; i++){
        if(n[i] == n[i+1]) c++;
        else ans = max(ans, c), c =  1;
    }
    cout << max(ans, c) << endl;
    return 0;
}