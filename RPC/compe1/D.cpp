#include<bits/stdc++.h>

using namespace std;

int main(){
    string x, y;
    int s;
    cin >> x >> y >> s;
    for(int i = 2; i <= 10; i++){
        for(int j = 2; j <= 10; j++){
            int valorx = 0, valory = 0;
            bool flag = true;
            for(char c : x){
                if(c - '0' >= i) flag = false;
                valorx = valorx * i + (c - '0');
            }
            for(char c : y){
                if(c - '0' >= j) flag = false;
                valory = valory * j + (c - '0');
            }
            if(flag && valorx + valory == s){
                cout << i << " " << j << endl;
                return 0;
            }
        }
    }
}