#include <bits/stdc++.h>
// #include <iostream>
#define maxn 200005
using namespace std;

namespace {

int T, n, m;
vector<int> adj[maxn];

int par[maxn];
double dp[maxn];

} // namespace

void DFS(int u, int p) {
  for (int v : adj[u]) {
    if (v == p) {
      continue;
    }

    if (p == n - 1) {
      dp[u] = 1.0;
    } else {
      int d = adj[p].size();
      dp[u] = (double) (d + dp[par[p]]) / (d - 1);
    }

    par[v] = u;
    DFS(v, u);
  }
}

double solve() {
  dp[n - 1] = 0;
  DFS(n - 1, -1);
  return dp[0];
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> T;
  while (T--) {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
      adj[i].clear();
    }

    cout << fixed << setprecision(10) << solve() << endl;
  }

  return 0;
}
