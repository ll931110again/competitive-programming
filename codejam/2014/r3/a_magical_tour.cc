#include <bits/stdc++.h>
#define maxn 1000005
using namespace std;

using i64 = long long;
namespace {

int T, n;

int p, q, r, s; // RNQ-generator
i64 a[maxn];

} // namespace

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> T;
  for (int tc = 1; tc <= T; tc++) {
    cin >> p >> q >> r >> s;
    for (int i = 0; i < n; i++) {}

    cout << "Case #" << tc << ": " << solve() << endl;
  }
  return 0;
}
