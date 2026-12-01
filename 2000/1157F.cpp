#pragma GCC optimize("Ofast,unroll-loops")
#include <bits/stdc++.h>
#pragma GCC target("avx2")
// #define int long long
using namespace std;

signed main() {
     int n;
     cin >> n;
     vector<int> v(n);
     for(int i = 0; i < n; i++) cin >> v[i];
     sort(v.begin(), v.end());
     map<int, int> oc;
     for(int i = 0; i < n; i++) oc[v[i]]++;
     pair<int, pair<int, int>> maxval = {0, {0, 0}};
     for(int i = 0; i < n; i++) {
          if(oc[v[i]] == 1) {
               int l = i;
               while(l != 0 && oc[v[l-1]] >= 2 && abs(v[l] - v[l-1]) <= 1) l--;
               if(l != 0 && oc[v[l-1]] == 1 && abs(v[l] - v[l-1]) <= 1) l--;
               if(maxval.first < (i - l + 1)) {
                    maxval.first = (i - l + 1);
                    maxval.second = {v[l], v[i]};
               }
               int r = i;
               while(r != n-1 && oc[v[r+1]] >= 2 && abs(v[r] - v[r + 1]) <= 1) r++;
               if(r != n-1 && oc[v[r+1]] == 1 && abs(v[r] - v[r + 1]) <= 1) r++;
               if(maxval.first < (r - i + 1)) {
                    maxval.first = (r - i + 1);
                    maxval.second = {v[i], v[r]};
               }

          }
     }
     for(int i = 0; i < n; i++) {
          if(oc[v[i]] > maxval.first) {
               maxval = {oc[v[i]], {v[i], v[i]}};
          }
     }
     int r = 0;
     while(r != n-1 && abs(v[r + 1] - v[r]) <= 1 && oc[v[r + 1]] >= 2) {
          r++;
     }
     if(r == n-1) {
          maxval.first = n;
          maxval.second ={v[0], v[n-1]};
     }
     cout<<maxval.first<<'\n';
     deque<int> d;
     for(int i = maxval.second.first; i <= maxval.second.second; i++) {
          d.push_back(i);
          for(int j = 0; j < oc[i] - 1; j++) {
               d.push_front(i);
          }
     }
     for(int j : d) {
          cout<<j <<' ';
     }
     cout<<'\n';
}
