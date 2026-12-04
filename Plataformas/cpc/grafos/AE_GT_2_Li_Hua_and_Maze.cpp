#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    cin >> n;
    while(n--){
        int k, m;
        cin >> k >> m;
        k--, m--;
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        x1--, y1--, x2--, y2--;
        if((x1 == 0 && y1 == 0) || (x1 == 0 && y1 == m) || (x1 == k && y1 == 0) || (x1 == k && y1 == m) || (x2 == 0 && y2 == 0) || (x2 == 0 && y2 == m) || (x2 == k && y2 == 0) || (x2 == k && y2 == m)){
            cout << 2 << endl;
        }else if (x1 != 0 && y1 != 0 && x1 != k && y1 != m && x2 != 0 && y2 != 0 && x2 != k && y2 != m){
            cout << 4 << endl;
        }else{
            cout << 3 << endl;
        }
    }
    return 0;
}