/**
 * Author: Alan Choque / lounger
 * Task: H. Nikita and Order Statistics
 * Date: 7/15/2026 5:05:30 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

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
const double PI = acos(-1.0);

void fft(vector<cd>& a, bool invert){
    int n = SIZE(a);
    for(int i = 1, j = 0; i < n; i++){
        int bit = n >> 1;
        while(j & bit){
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if(i < j){
            swap(a[i], a[j]);
        }
    }
    for(int len = 2; len <= n; len <<= 1){
        double angle = 2.0 * PI / len;
        if(invert){
            angle = -angle;
        }
        cd wlen(cos(angle), sin(angle));
        for(int i = 0; i < n; i+=len){
            cd w = 1;
            for(int j = 0; j < len / 2; j++){
                cd u = a[i + j];
                cd v = a[i + j + len / 2] * w;
                a[i + j] = u  + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    if(invert){
        for(cd& x : a){
            x /= n;
        }
    }
}

vl convolution(const vl& a, const vl& b){
    if(a.empty() || b.empty()){
        return {};
    }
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
    fft(fa, true);
    vl result(resulttam);
    fore(i, resulttam){
        result[i] = llround(fa[i].real());
    }
    return result;
}

/*
vl bconvulation(const vl& a, const vl& b, int limit){
    vl c = convolution(a, b);
    if(SIZE(c) > limit + 1){
        c.resize(limit + 1);
    }
    for(ll& x : c){
        x = x > 0;
    }
    return c;
}

vl polynomialpower(vl base, int exponent, int limit){
    vl result(1, 1);
    while(exponent > 0){
        if(exponent & 1){
            result = bconvulation(result, base, limit);
        }
        exponent >>= 1;
        if(exponent > 0){
            base = bconvulation(base, base, limit);
        }
    }
    return result;
}*/


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, x;
    cin >> n >> x;
    ll pref = 0;
    vl cnt(n + 1);
    cnt[0]++;
    fore(i, n){
        int valor;
        cin >> valor;
        //cout << "prefijo " << pref << endl;
        pref += valor < x;
        //cout << valor << " < " << x << endl;
        cnt[pref]++;
    }
    vl rev = cnt;
    //for(int i = 0; i < SIZE(cnt); i++){
      //  cout << "frecuencia del prefijo: " << i << " tiene " << cnt[i] << " frecuencias" << endl;
    //}
    reverse(all(rev));
    /*cout << "rev\n";
    out(rev);
    cout << endl;
    cout << "cnt\n";
    out(cnt);
    cout << endl;
    */
    vl conv = convolution(cnt, rev);
    vl res(n + 1);
    for(auto x : cnt){
        res[0] += x * (x - 1) / 2;
    }
    /*cout << "valores de las frecuencias\n ";
    out(cnt);
    cout << endl;
    cout << "valores de las convulaciones\n";
    out(conv);
    cout << endl;
    */
    for(int i = 1; i <= n; i++){
        //cout << "valor para res[" << i << "] = " << conv[n - 1] << endl;
        res[i] = conv[n - i];
    }
    out(res);
    cout << endl;
    // cantidad * (cantidad - 1) / 2
    // res[i] = conv[n - i];

}


