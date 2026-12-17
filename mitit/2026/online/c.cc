#include <bits/stdc++.h>
#define maxn 3005
using i64 = long long;
using namespace std;

namespace {

int T, n, k;
i64 s, d;

struct Item {
  i64 position;
  i64 speed;
};

Item items[maxn];

// dp[i][j] = minimum number of dinosaurs needed to cover 0..i, with j = 0 if the last dinosaur is moving left, j = 1 if the last dinosaur is moving right
int dp[maxn][2];

// reachable[i][j] = the furthest position that can be reached by the last dinosaur moving in direction j, starting from position i
int reachable[maxn][2]; 

} // namespace

bool solve() {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < 2; j++) {
      int pos;
      if (j == 0) {
        // moving left
        pos = i - 1;
        while (pos >= 0 && (items[i].position == items[pos].position || items[i].position - d * s <= items[pos].position - d * items[pos].speed)) {
          pos--;
        }
        reachable[i][j] = pos + 1;
      } else {
        // moving right
        pos = i + 1;
        while (pos < n && (items[i].position == items[pos].position || items[i].position + d * s >= items[pos].position + d * items[pos].speed)) {
          pos++;
        }
        reachable[i][j] = pos - 1;
      }
    }
  }

  dp[0][0] = dp[0][1] = 1;
  for (int i = 1; i < n; i++) {
    dp[i][0] = n + 1;
    for (int z = i - 1; z >= 0; z--) {
      if (reachable[i][0] <= z) {
        dp[i][0] = min(dp[i][0], dp[z][0] + 1);
      }

      if (reachable[z][1] + 1 >= reachable[i][0]) {
        dp[i][0] = min(dp[i][0], dp[z][1] + 1);
      }
    }

    dp[i][1] = dp[i - 1][0] + 1;
    for (int z = i - 1; z >= 0; z--) {
      if (reachable[z][1] <= i) {
        dp[i][1] = min(dp[i][1], dp[z][1] + 1);
      }
    }
  }

  if (dp[n - 1][0] <= k) {
    return true;
  }
  for (int i = 0; i < n; i++) {
    if (reachable[i][1] >= n - 1 && dp[i][1] <= k) {
      return true;
    }
  }
  return false;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> T;
  while (T--) {
    cin >> n >> s >> k >> d;
    for (int i = 0; i < n; i++) {
      cin >> items[i].position >> items[i].speed;
    }

    sort(items, items + n, [](const Item& x, const Item& y) {
      return x.position < y.position;
    });

    if (solve()) {
      cout << "YES" << endl;
    } else {
      cout << "NO" << endl;
    }
  }

  return 0;
}
