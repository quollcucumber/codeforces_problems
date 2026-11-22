// #pragma GCC optimize("Ofast,unroll-loops")
#include <bits/stdc++.h>
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define int long long
using namespace std;
struct line {
     int m,c;
     int operator () (int x) const {return m*x + c;};
};
const int MAXVAL = 1e9;
struct LCT {
     vector<line> v;
     vector<int> children[2];
     int newnode(){
          v.push_back({0, LONG_LONG_MAX/4});
          children[0].push_back(-1);
          children[1].push_back(-1);
          return v.size()-1;
     }
     int child(int pos, bool lr) {
          if(children[lr][pos] == -1) children[lr][pos] = newnode();
          return children[lr][pos];
     }
     void insert(line a, int pos = 0, int l = 0, int r = MAXVAL) {
          int mid = (l + r) / 2;
          if(v[pos](mid) > a(mid)) swap(v[pos], a);
          if(l + 1 == r) return;
          if(a(l) < v[pos](l)) insert(a, child(pos, 0), l, mid);
          if(a(r) < v[pos](r)) insert(a, child(pos, 1), mid, r);
     }
     int query(int index, int pos = 0, int l = 0, int r = MAXVAL) {
          int mid = (l + r) / 2;
          int minval = v[pos](index);
          if(index < mid) return min(minval, query(index, child(pos, 0), l, mid));
          if(index > mid) return min(minval, query(index, child(pos, 1), mid, r));
          return minval;
     }
};
const int MAXN = 500005;
int f[MAXN];
vector<int> neighbors[MAXN];
vector<int> children[MAXN];
bool seenroot[MAXN];
int sz[MAXN];
int root(int node) {
     sz[node] = 1;
     seenroot[node] = true;
     for(int i : neighbors[node]) {
          if(!seenroot[i]) {
               children[node].push_back(i);
               sz[node] += root(i);
          }
     }
     return sz[node];
}
int dfsf(int node) {
     if(f[node] != -1) return f[node];
     if(children[node].empty()) return f[node] = 1;
     int minval = LONG_LONG_MAX;
     for(int i : children[node]) minval = min(minval, dfsf(i) + (sz[node] - sz[i]) * (sz[node] - sz[i]));
     return f[node] =  minval;
}
signed main() {
     fill(f, f + MAXN, -1);
     int n;
     cin >> n;
     if(n == 2) {
          cout<<2<<'\n';
          return 0;
     }
     for(int i = 0; i < n - 1; i++) {
          int a, b;
          cin >>  a >> b;
          neighbors[a].push_back(b);
          neighbors[b].push_back(a);
     }
     int r = -67;
     for(int i = 1; i <= n; i++) {
          if(neighbors[i].size() > 1) {
               r = i;
               root(r);
               break;
          }
     }
     assert(r != -67);
     dfsf(r);
     int minval = LONG_LONG_MAX;
     for(int i = 1; i <= n; i++) {
          // ok if you pick a and b it's f[a] + f[b] + (n-sz[a]-sz[b]) ^ 2
          // = f[a] + f[b] + (n-sz[a]) ^ 2 - 2 * sz[b] * (n-sz[a]) + sz[b] ^ 2
          LCT tree;
          tree.newnode();
          for(int j : children[i]) {
               minval = min(minval, tree.query(sz[j]) + sz[j] * sz[j] + f[j]);
               line a = {2 * (sz[j] - n), (n-sz[j]) * (n-sz[j]) + f[j]};
               tree.insert(a);
          }
     }
     cout<< n * (n - 1) / 2 + (n * n  - minval) / 2<<'\n';
     return 0;
}
