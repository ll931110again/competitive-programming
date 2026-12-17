#include <bits/stdc++.h>
#define maxn 200005
#define maxk 20
using namespace std;
 
namespace {
 
int T, n;
pair<int,int> a[maxn];
unordered_map<int, int> positive_map, negative_map;
 
} // namespace
 
void solve() {
  if (n <= 20) {
    for (int i = 1; i < (1 << n); i++) {
      int sum = 0;
      vector<int> result;
      for (int j = 0; j < n; j++) {
        if (i & (1 << j)) {
          sum += a[j].first;
          result.push_back(a[j].second);
        }
      }
 
      if (sum == 0) {
        cout << result.size();
        for (int x : result) {
          cout << ' ' << x;
        }
        cout << endl;
        return;
      }
    }
 
    cout << -1 << endl;
    return;
  }
 
  // one element
  for (int i = 0; i < n; i++) {
    if (a[i].first == 0) {
      cout << 1 << ' ' << a[i].second << endl;
      return;
    }
  }
 
  // two antipodal elements
  for (int i = 0; i + 1 < n; i++) {
    if (a[i].first + a[i + 1].first == 0) {
      cout << 2 << ' ' << a[i].second << ' ' << a[i + 1].second << endl;
      return;
    }
  }
 
  // one strip
  for (int i = 1; i + 1 < n; i++) if (a[0].first + a[i].first + a[i + 1].first == 0) {
    cout << 3 << ' ' << a[0].second << ' ' << a[i].second << ' ' << a[i + 1].second << endl;
    return;
  }
 
  // two strips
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
