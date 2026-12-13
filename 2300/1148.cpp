#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    int n;
    cin >> n;
    vector<pair<int, int>> s(n), t(n);
    for (int i = 0; i < n; i++) cin >> s[i].first, s[i].second = i;
    for (int i = 0; i < n; i++) cin >> t[i].first, t[i].second = i;
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());
    vector<int> dif(n);
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += t[i].first - s[i].first;
        dif[i] =t[i].first - s[i].first;
        if (total < 0) {
            cout<<"NO\n";
            return 0;
        }
    }
    if (total != 0) {
        cout<<"NO\n";
        return 0;
    }
    cout<<"YES\n";
    vector<pair<int, pair<int, int>>> ans;
    stack<pair<int, int>> sta;
    for (int i = 0; i < n; i++) {
        if (dif[i] > 0) {
            sta.push({dif[i], s[i].second});
        }else {
            while (dif[i] < 0) {
                pair<int, int> j = sta.top();
                if (j.first >= -dif[i]) {
                    ans.push_back({j.second + 1, {s[i].second + 1,-dif[i]}});
                    sta.top().first += dif[i];
                    dif[i] = 0;
                }else {
                    dif[i] += j.first;
                    ans.push_back({j.second + 1, {s[i].second + 1,j.first}});
                    sta.pop();
                }
            }
        }
    }
    cout<<ans.size()<<'\n';
    for (pair<int, pair<int, int>> i : ans) {
        cout<<i.first<<' '<<i.second.first<<' '<<i.second.second<<'\n';
    }
}
