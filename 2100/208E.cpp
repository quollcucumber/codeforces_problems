#pragma GCC optimize("Ofast,unroll-loops")
#include <bits/stdc++.h>
#pragma GCC target("avx2")
// #define int long long
using namespace std;
const int MAXN = 1e5+5;
vector<int> children[MAXN];
int parent[MAXN];
int depth[MAXN];
int pos = 0;
pair<int, int> tours[MAXN];
vector<int> nodesatd[MAXN * 2];
void tour(int node, int d) {
     depth[node] = d;
     tours[node].first = pos;
     nodesatd[d].push_back(pos++);
     for(int i : children[node]) tour(i, d + 1);
     tours[node].second = pos-1;
}
int jmp[MAXN][20];
int n;
void calc() {
     for(int i = 0; i < n; i++) jmp[i + 1][0] = parent[i];
     for(int i = 1; i < 20; i++) {
          for(int j = 1; j <= n; j++) {
               jmp[j][i] = jmp[jmp[j][i-1]][i-1];
          }
     }
}
int jump(int node, int dist) {
     for(int i = 19; i >= 0; i--) {
          if(dist >= (1<<i)) {
               dist -= (1 << i);
               node = jmp[node][i];
          }
     }
     return node;
}
signed main() {
     cin >> n;
     for(int i = 0; i < n; i++) cin >> parent[i];
     for(int i = 0; i < n; i++) if(parent[i]) children[parent[i]].push_back(i + 1);
     for(int i = 0; i < n; i++) if(!parent[i]) tour(i + 1, 0);
     for(int i = 0; i < n; i++) sort(nodesatd[i].begin(), nodesatd[i].end());
     calc();
     int m;
     cin >> m;
     for(int i = 0; i < m; i++) {
          int node, dist;
          cin >> node >> dist;
          node = jump(node, dist);
          if(node == 0) {
               cout<<0<<' ';
          }else {
               int d = depth[node] +  dist;
               int total = 0;
               // start is first val >= than first
               int l = 0, r = nodesatd[d].size();
               while(l + 1 < r) {
                    int mid = (l + r) / 2 - 1;
                    if(nodesatd[d][mid] >= tours[node].first) {
                         r = mid + 1;
                    }else {
                         l = mid + 1;
                    }
               }
               int start = l;
               //end is last value <= second
               l = 0, r = nodesatd[d].size();
               while(l + 1 < r) {
                    int mid = (l + r) / 2;
                    if(nodesatd[d][mid] > tours[node].second) {
                         r = mid;
                    }else {
                         l = mid;
                    }
               }
               cout<<(l - start)<<' ';
               // for(int j : nodesatd[d]) {
                    // if(tours[node].first <= j && j <= tours[node].second) {
                         // total++;
                    // }
               // }
               // cout<<total-1<<' ';
          }
     }
     cout<<'\n';
}
