// #include <bits/stdc++.h>
#include <iostream>
#define maxn 1005
using namespace std;

namespace {

int T, m, n;
string s[maxn];
} // namespace

bool solve() {
  if (m % 2 && n % 2) {
    return false;
  }

  if (n == 2) {
    int xor_value[2] = {0, 0};
    for (int j = 0; j < m; j++) {
      int d[2] = {s[0][j] - '0', s[1][j] - '0'};
      if (xor_value[0] == 1 && d[0] == 0) {
        return false;
      } else {
      xor_value[0] ^= d[0];
      xor_value[1] ^= d[1];
    }

    return (xor_value[0] == 0 && xor_value[1] == 0);
  }

  return false;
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
