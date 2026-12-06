#include <bits/stdc++.h>
// #include <iostream>
// #include <unordered_set>
#define maxn 3000005
using namespace std;

namespace {

int n, q;
vector<int> adj[maxn];
int enter[maxn], outs[maxn], timer;
int parent[maxn];

} // namespace

bool is_parent(int u, int v) {
  return enter[u] <= enter[v] && outs[v] <= outs[u];
}

void DFS(int u, int p) {
  enter[u] = ++timer;
  for (int v : adj[u]) if (v != p) {
    parent[v] = u;
    DFS(v, u);
  }
  outs[u] = ++timer;
}

int solve(int u, int v) {
  if (is_parent(v, u)) {
    swap(u, v);
  }

  unordered_set<int> nodes;
  nodes.insert(u);
  nodes.insert(v);

  while (!is_parent(u, v)) {
    u = parent[u];
    nodes.insert(u);
  }
  while (!is_parent(v, u)) {
    v = parent[v];
    nodes.insert(v);
  }

  int ans = 0;
  while (nodes.find(ans) != nodes.end()) {
    ans++;
  }

  return ans;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  cin >> n;
  for (int i = 0; i < n; i++) {
    adj[i].clear();
  }

  for (int i = 0; i + 1 < n; i++) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  timer = 0;
  parent[0] = -1;
  DFS(0, -1);

  cin >> q;
  while (q--) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    cout << solve(u, v) + 1 << endl;
  }

  return 0;
}