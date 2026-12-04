#include<bits/stdc++.h>

using namespace std;

int main(){
    int n;
    long long k;
    cin >> n >> k;
    vector<int> c(n);
    long long lo = 0, hi = 0;
    for(int &i : c){
        cin >> i;
        if(i > lo) lo = i;
        hi += i;
    }
    hi += (n - 1);
    while(lo < hi){
        long long mitad = (lo + hi) >> 1;
        int linea = 1;
        long long ac = -1;
        bool flag = true;
        for(int i : c){
            if(ac + 1 + i <= mitad){
                ac += 1 + i;
            }else{
                linea++;
                ac = i;
                if(linea > k){
                    flag = false;
                    break;
                }
            }
        }
        if(flag){
            hi = mitad;
        }else{
            lo = mitad + 1;
        }
    }
    cout << lo << endl;
    return 0;
}