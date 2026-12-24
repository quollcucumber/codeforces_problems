#pragma GCC optimize("Ofast,unroll-loops")
#include <bits/stdc++.h>
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define int long long
const int MAXN = 200005;
using namespace std;
vector<int> neighbours[MAXN];
vector<int> children[MAXN];
bool seenroot[MAXN];
int n, c;
int a[MAXN];
int parent[MAXN];
void root(int node) {
    seenroot[node] = true;
    for(int i : neighbours[node]) {
        if(!seenroot[i]) {
            children[node].push_back(i);
            parent[i] = node;
            root(i);
        }
    }
}
bool seen[MAXN][2];
int cached[MAXN][2];
int dp(int pos, bool prev) {
    if(seen[pos][prev]) return cached[pos][prev];
    seen[pos][prev] = true;
    int maxval = 0;
    for(int i : children[pos]) maxval += dp(i, false); // if you don't take it
    int take = a[pos];
    if(prev) take -= 2 * c;
    for(int i : children[pos]) take += dp(i, true);
    return cached[pos][prev] = max(take, maxval);
}
void solve() {
    cin >> n >> c;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) {
        seenroot[i] = false;
        neighbours[i].clear();
        children[i].clear();
        seen[i][0] = false;
        seen[i][1] = false;
    }
    for(int i = 0; i < n-1; i++) {
        int a, b;
        cin >> a>> b;
        neighbours[a].push_back(b);
        neighbours[b].push_back(a);
    }
    root(1);
    cout<<dp(1, 0)<<'\n';
}
signed main() {
    int t;
    cin >> t;
    while(t--)solve();
}
