#include<bits/stdc++.h>
#include <cmath>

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
    double x1, y1, x2, y2, b;
    cin >> x1 >> y1 >> x2 >> y2 >> b;
    double c1 = (x1 + x2) / 2;
    double c2 = (y1 + y2) / 2;
    double a = b / 2;
    double dx = (x2 - x1) / 2, dy = (y2 - y1) / 2;
    double rx = sqrtl(a*a - dy * dy), ry = sqrtl(a*a - dx * dx);
    cout << fixed << setprecision(10);
    cout << c1 - rx << " " << c2 - ry << " " << c1 + rx << " " << c2 + ry << endl;
}
