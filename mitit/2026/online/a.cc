// #include <bits/stdc++.h>
#include <iostream>
#include <unordered_map>
#define maxn 200005
#define maxk 20
using namespace std;

namespace {

int T, n;
pair<int,int> a[maxn];
unordered_map<int, int> positive_map, negative_map;

} // namespace

void solve() {
  for (int i = 0; i < n; i++) {
    if (a[i].first == 0) {
      cout << 1 << ' ' << a[i].second << endl;
      return;
    }
  }

  for (int i = 0; i + 1 < n; i++) {
    if (a[i].first + a[i + 1].first == 0) {
      cout << 2 << ' ' << a[i].second << ' ' << a[i + 1].second << endl;
      return;
    }
  }

  for (int i = 0; i + 1 < n; i++) if (a[i].first > 0 && a[i + 1].first < 0) {
    for (int j = i + 2; j + 1 < n; j++) if (a[j].first < 0 && a[j + 1].first > 0) {
      cout << 4 << ' ' << a[i].second << ' ' << a[i + 1].second << ' ' << a[j].second << ' ' << a[j + 1].second << endl;
      return;
    }
    break;
  }

  for (int i = 0; i + 1 < n; i++) if (a[i].first < 0 && a[i + 1].first > 0) {
    for (int j = i + 2; j + 1 < n; j++) if (a[j].first > 0 && a[j + 1].first < 0) {
      cout << 4 << ' ' << a[i].second << ' ' << a[i + 1].second << ' ' << a[j].second << ' ' << a[j + 1].second << endl;
      return;
    }
    break;
  }

  // one strip
  for (int i = 1; i < n; i++) if ((a[i].first > 0) != (a[0].first > 0)) {
    if (i == 1) {
      continue;
    }
    cout << 3 << ' ' << a[0].second << ' ' << a[i - 1].second << ' ' << a[i].second << endl;
    return;
  }

  vector<int> positives, negatives;
  for (int i = 0; i < n; i++) {
    if (a[i].first > 0) {
      positives.push_back(i);
    } else if (a[i].first < 0) {
      negatives.push_back(i);
    }
  }

  if (positives.size() > maxk) {
    positives.resize(maxk);
  }

  if (negatives.size() > maxk) {
    negatives.resize(maxk);
  }

  positive_map.clear();
  negative_map.clear();

  for (int i = 1; i < (1 << (int)positives.size()); i++) {
    int sum = 0;
    for (int j = 0; j < (int)positives.size(); j++) {
      if (i & (1 << j)) {
        sum += a[positives[j]].first;
      }
    }

    positive_map[sum] = i;
  }

  for (int i = 1; i < (1 << (int)negatives.size()); i++) {
    int sum = 0;
    for (int j = 0; j < (int)negatives.size(); j++) {
      if (i & (1 << j)) {
        sum -= a[negatives[j]].first;
      }
    }
    negative_map[sum] = i;
  }

  for (auto entry : positive_map) {
    int sum = entry.first;
    if (negative_map.find(sum) == negative_map.end()) {
      continue;
    }

    int pos_mask = entry.second;
    int neg_mask = negative_map[sum];

    vector<int> result;
    for (int j = 0; j < (int)positives.size(); j++) {
      if (pos_mask & (1 << j)) {
        result.push_back(a[positives[j]].second);
      }
    }

    for (int j = 0; j < (int)negatives.size(); j++) {
      if (neg_mask & (1 << j)) {
        result.push_back(a[negatives[j]].second);
      }
    }

    cout << result.size();
    for (int x : result) {
      cout << ' ' << x;
    }
    cout << endl;
    return;
  }

  cout << -1 << endl;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> T;
  while (T--) {
    cin >> n;
    for (int i = 0; i < n; i++) {
      cin >> a[i].first;
      a[i].second = i + 1;
    }

    sort(a, a + n, [](const pair<int, int>& x, const pair<int, int>& y) {
      return abs(x.first) < abs(y.first);
    });

    solve();
  }

  return 0;
}
