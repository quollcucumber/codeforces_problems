// #pragma GCC optimize("Ofast,unroll-loops")
#include <bits/stdc++.h>
// #pragma GCC target("avx2")
using namespace std;
#define int long long

void solve() {
    int n;
    cin >> n;
    if(n == 2) {
        cout<<1<<'\n';
        cout<<"2 1"<<'\n';
        cout<<1<<'\n';
        cout<<1<<' '<<2<<'\n';
        return;
    }
    vector<pair<int, int>> instr;
    for(int i = 0; i < (n-1) / 2; i++) {
        instr.push_back({i + (n)/2 + 1, 1});
    }
    for(int i = 0; i < (n-1) - (n-1) / 2; i++) {
        instr.push_back({(n-1) - (n-1) / 2 - i, n});
    }
    int total = 0;
    for(pair<int, int> i : instr) total += (i.first - i.second) * (i.first - i.second);
    cout<<total<<'\n';
    cout<<n/2 + 1 <<' ';
    for(int i = 1; i < n/2; i++) {
        cout<<i<<' ';
    }
    for(int i = (n/2 + 2); i <= n; i++) {
        cout<<i<<' ';
    }
    cout<<n/2<<'\n';
    cout<<instr.size()<<'\n';
    for(pair<int, int> i : instr) {
        cout<<i.first<<' '<<i.second<<'\n';
    }
}
signed main() {
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
