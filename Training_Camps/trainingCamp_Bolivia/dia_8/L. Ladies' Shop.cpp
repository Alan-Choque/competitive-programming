/**
 * Author: Alan Choque / lounger
 * Task: L. Ladies' Shop
 * Date: 7/15/2026 6:25:44 PM
 * "Code beyond limits, Road to World Finals."
 */

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
#define mp make_pair
#define ff first
#define ss second
#define vi vector<int>
#define vl vector<ll>
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vii vector<pii>
#define vll vector<pll>
#define vvi vector<vi>
#define vvl vector<vl>
#define in(v) for(auto &i : v) cin >> i;
#define out(v) for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()


using cd = complex<double>;
const double PI = acos(-1);

void fft(vector<cd> & a, bool invert) {
    int n = a.size();

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd & x : a)
            x /= n;
    }
}

vector<cd> fa,fb;

int sz=-1;

vector<int> multiply(vector<int> const& a, vector<int> const& b, int m, int limit) {
    int resulttam = SIZE(a) + SIZE(b) - 1;
    int n = 1;
    while(n < resulttam){
        n <<= 1;
    }
    vector<cd> fa(all(a));
    vector<cd> fb(all(b));
    fa.resize(n);
    fb.resize(n);
    fft(fa, false);
    fft(fb, false);
    fore(i, n){
        fa[i] *= fb[i];
    }
	int t=min(m+1,n);
    vector<int> result(t);
    for (int i = 0; i < t; i++)
        result[i] = min(limit,(int)round(fa[i].real()));
    return result;
}

vector<int> power(vector<int> &a, int exp, int m){
	vector<int> res(1,1);
	int e=exp;
	
	while(exp){
		if(exp&1)
			res=multiply(res,a,m,e+1);
	
		exp>>=1;
		if(exp)	
			a=multiply(a,a,m,e+1);
	}
	return res;
}

const int MAX_M=1e6+1;

bool bags[MAX_M];

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
    int n,m; cin>>n>>m;
    vector<int> a(m+1);
    
    int f=-1;
    for(int i=0;i<n;i++){
        int b; cin>>b;
        a[b]=1;
        bags[b]=1;
    	if(f==-1) f=b;
    }
    a[0]=1;
    
    int exp=(m/f);
    a=power(a,exp,m);
    
    vector<int> ans;
    bool ok=1;
    for(int i=1;i<=m;i++){
    	if((a[i] && !bags[i]) or (!a[i] && bags[i]))
    		ok=0;
		if(a[i]==exp && bags[i])
			ans.push_back(i);
    }
 
  
    if(ok){
    	cout<<"YES\n"<<ans.size()<<"\n";
    	for(auto &v:ans) cout<<v<<" ";
    	cout<<"\n";
    } else{
    	cout<<"NO\n";
    }
}
