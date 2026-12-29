#include <bits/stdc++.h>
#define int long long
using namespace std;
#define double long double
void solve() {
    int x, y, a , b;
    cin >> x >> y >> a >> b;
    if(a > b) swap(a, b);
    if(x > y) swap(x, y);
    int total = 0;
    while(true) {

        if(x >= y) {
            int num =  min(x / (a + b), y / (a + b));
            x -= num * (a + b);
            y -= num * (a + b);
            total += 2 * num;
        }
        if(x > y) swap(x, y);
        if(x >= a && y >= b) {
            int dif = b - a;
            int difxy = y - x;
            int num = 1e10;
            if(dif != 0) num = max(1ll, difxy / dif);
            num = min(num, x / a);
            num = min(num, y / b);
            x -= a * num;
            y -= b * num;
            total+= num;
        }else {
            cout<<total<<'\n';
            return;
        }
    }
}
signed main() {
    int t;
    cin >> t;
    while(t--) solve();
}
