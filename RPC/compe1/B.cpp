#include<bits/stdc++.h>

using namespace std;

int main(){
    int edad1, pagoanual1;
    int edad2, pagoanual2;
    int esperanza;
    cin >> edad1 >> pagoanual1;
    cin >> edad2 >> pagoanual2;
    cin >> esperanza;
    int res1 = esperanza - edad1;
    int res2 = esperanza - edad2;
    if(res1 * pagoanual1 >= res2*pagoanual2){
        cout << 1 << endl;
    }else{
        cout << 2 << endl;
    }
}