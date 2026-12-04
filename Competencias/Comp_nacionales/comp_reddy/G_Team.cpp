#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t, res=0;
    cin>>t;
    while(t--){
        int a,b,c;
        cin>>a>>b>>c;
        if(a+b == 2 || a+c == 2 || b+c== 2){
            res++;
        }
        
    }
    cout<<res<<endl;
    return 0;
}