#include <bits/stdc++.h>
#define maxn 1005
using namespace std;

namespace {

int T, m, n;
string s[maxn];
} // namespace

bool solve() {
  int cur = 0;
  for (int i = 0; i < m; i++) {
    int nxt = 0;
    for (int j = 0; j < n; j++) if (s[i][j] == '1') {
      nxt ^= 1;
    }

    if (i == 0) {
      cur = nxt;
      continue;
    }

    bool can_toggle = false;
    for (int j = 0; j < n; j++) if (s[i][j] == '1' && s[i - 1][j] == '1') {
      can_toggle = true;
      break;
    }

    if (cur && !can_toggle) {
      return false;
    }

    if (cur && can_toggle) {
      nxt ^= 1;
    }

    cur = nxt;
  }

  return (cur == 0);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> T;
  while (T--) {
    cin >> m >> n;
    for (int i = 0; i < m; i++) {
      cin >> s[i];
    }

    cout << (solve() ? "YES" : "NO") << endl;
  }

  return 0;
}
