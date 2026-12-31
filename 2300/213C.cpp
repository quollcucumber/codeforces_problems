#include <bits/stdc++.h>
#define int long long
using namespace std;
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    multiset<int> s;
    int b;
    cin >> b;
    s.insert(b);
    int total = 0;
    for(int i = 0; i < n-1; i++) {
        int a;
        cin >> a;
        a -= i + 1;
        if(a < *prev(s.end())) {
            total += *prev(s.end()) - a;
            s.erase(prev(s.end()));
            s.insert(a);
            s.insert(a);
        }else {
            s.insert(a);
        }
    }
    cout<<total<<'\n';
}
