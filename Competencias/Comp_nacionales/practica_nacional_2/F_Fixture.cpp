#include<bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int n;
    cin >> n;
    int suma = 0, c=0;
    vector<int> v(n);
    for(int i = 0; i < n; i++){
        int x;
        cin >> x;
        if(x == 1) {
            suma++;
            c++;
        }
        else{
            suma--;
            c = 0;
        }
        if(c >= 3) suma++;
    }
    cout << suma << endl;
    return 0;
}