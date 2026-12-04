/**
 * Author: Alan Choque / lounger
 * Task: A. Pythagorean Theorem II
 * Date: 3/31/2026 11:30:25 AM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, ca = 0;
    cin >> n;
    //vl cuadrados(n + 1, 0);
    /*
    for(int m = 2; m * m <= N; m++){
        for(int n = 1; n < m; n++){
            if(__gcd(m, n) == 1 && (m + n) % 2 == 1){
                int c_primitivo = m * m + n * n;
                if(c_primitivo > N) break;
                c += (N / c_primitivo);
            }
        }
    }
    */
    for(int a = 1; a <= n; a++){
        for(int b = a; b <= n; b++){
            long long suma = (long long)a * a + (long long)b * b;
            if(suma > (long long)n * n) break; 
            int c = sqrt(suma);
            if(c * c == suma) ca++;
        }
    }
    /*
    for(int i = 1; i <= n; i++){
        cuadrados[i] = i * i;
    }
    for(int a = 1; a <= n; a++){
        for(int b = a; b <= n; b++){
            ll target = (ll)a * a + (ll)b * b;
            if(target > cuadrados[n]) break;
            int lo = b;
            int hi = n;
            bool ok = false;
            while(lo <= hi){
                int mid =  (lo + hi) >> 1;
                if(cuadrados[mid] == target){
                    ok = true;
                    break;
                }
                else if(cuadrados[mid] < target){
                    lo = mid + 1;
                }else{
                    hi = mid - 1;
                }
            }
            if(ok) c++;
        }
    }
    */
    cout << ca << endl;

}
