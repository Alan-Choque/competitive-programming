#include <bits/stdc++.h>
using namespace std;
bool base(char baseD, char baseAC){
    if (baseD == 'C')
        return baseAC == 'F';
    if (baseD == 'F')
        return baseAC == 'C';
    if (baseD == 'B')
        return baseAC == 'S';
    if (baseD == 'S')
        return baseAC == 'B';
}
int main()
{
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    string RNA;
    while (cin >> RNA)
    {
        int n = RNA.size();
        int c = 0;
        stack<char> p;
        for (int i = 0; i < n; i++)
        {
            if (p.empty() || !base(p.top(), RNA[i])){
                p.push(RNA[i]);
            }
            else{
                while (true){
                    if (p.empty()){
                        i--;
                        break;
                    }
                    else if (base(p.top(), RNA[i])){
                        c++;
                        p.pop();
                        i++;
                    }
                    if (!p.empty() && !base(p.top(), RNA[i])){
                        i--;
                        break;
                    }
                    if (i >= n){
                        i--;
                        break;
                    }
                }
            }
        }
        cout << c << endl;
    }
    return 0;
}