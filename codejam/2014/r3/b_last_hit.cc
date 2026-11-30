#include <bits/stdc++.h>
#define maxn 105
#define maxh 205
#define maxk 1005
using namespace std;

using i64 = long long;
namespace {

int T, n, p, q;
int dp[maxn][maxh][maxk][2];
} // namespace

struct Monster {
  int hp;
  int gold;
};

Monster monsters[maxn];

int rec(int idx, int hp_left, int extra_turns, int turn) {
  if (idx >= n) {
    return 0;
  }

  if (dp[idx][hp_left][extra_turns][turn] >= 0) {
    return dp[idx][hp_left][extra_turns][turn];
  }

  // if tower turn, there's only one choice of shooting the monster
  if (turn) {
    int _idx = idx;
    int _hp_left = hp_left - q;

    if (_hp_left <= 0) {
      _idx++;
      _hp_left = monsters[_idx].hp;
    }

    return dp[idx][hp_left][extra_turns][turn] = rec(_idx, _hp_left, extra_turns, turn ^ 1);
  } else {
    // if our turn, now we can choose either to shoot the monster, use a reserved turn, or save a
    // turn

    // save a shoot and pass it to the tower
    int ans = 0;
    if (extra_turns + 1 < maxk) {
      ans = rec(idx, hp_left, extra_turns + 1, turn ^ 1);
    }

    int _idx = idx;
    int _hp_left = hp_left - p;
    int gold = 0;
    if (_hp_left <= 0) {
      gold = monsters[idx].gold;
      _idx++;
      _hp_left = monsters[idx + 1].hp;
    }

    // use the default turn, and afterthat turn is passed to the tower
    ans = max(ans, gold + rec(_idx, _hp_left, extra_turns, turn ^ 1));

    // use the reserved turn, after which we can shoot again
    if (extra_turns > 0) {
      ans = max(ans, gold + rec(_idx, _hp_left, extra_turns - 1, turn));
    }

    return dp[idx][hp_left][extra_turns][turn] = ans;
  }

  return 0;
}

int solve() {
  return rec(0, monsters[0].hp, 0, 0);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> T;
  for (int tc = 1; tc <= T; tc++) {
    cin >> p >> q >> n;
    for (int i = 0; i < n; i++) {
      cin >> monsters[i].hp >> monsters[i].gold;
    }

    memset(dp, -1, sizeof dp);
    cout << "Case #" << tc << ": " << solve() << endl;
  }
  return 0;
}
