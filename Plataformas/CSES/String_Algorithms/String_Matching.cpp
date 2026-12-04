#include <bits/stdc++.h>
using namespace std;
int main()
{
    string patron, t;
    cin >> t >> patron;
    int n = patron.size();
    vector<int> phi(n);
    int i =  0;
    phi[0] = 0;
    int matches = 0;
    for(int j = 1;  j < n; j++){
        while( i > 0 && patron[i] != patron[j]) i = phi[ i - 1];
        if(patron[i] == patron[j]) i++;
        phi[j] = i;
    }
    long long m = t.size();
    for(int j = 0, i = 0; j < m; j++){
        while(i > 0 && patron[i] != t[j]) i = phi[i - 1];
        if(patron[i] == t[j]) i++;
        if( i == n){    
            matches++;
            i = phi[i - 1];
        }
    }
    cout << matches << endl;
    return 0;
}