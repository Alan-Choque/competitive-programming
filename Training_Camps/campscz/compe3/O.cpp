#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    while(n--){
        vector<int> a(7);
        for(int &i : a) cin >> i;
        sort(a.begin(), a.end());
        int suma = (a[6]) - (a[0] + a[1] + a[2] + a[3] + a[4] + a[5]);
        cout << suma << endl;
    }
}
