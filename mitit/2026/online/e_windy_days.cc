#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <cmath>
 
using namespace std;
 
struct State {
    double val;
    int type; // 0 = vertex, 1 = hub
    int id;
    bool operator>(const State& other) const {
        return val > other.val;
    }
};
 
void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;
 
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
 
    const double INF = 1e18;
    vector<double> dist(n + 1, INF);
    vector<double> hub_val(n + 1, INF);
    vector<double> known_sum(n + 1, 0.0);
    vector<int> unfin_cnt(n + 1, 0);
    vector<bool> finalized(n + 1, false);
 
    for (int i = 1; i <= n; ++i) {
        unfin_cnt[i] = (int)adj[i].size();
    }
 
    priority_queue<State, vector<State>, greater<State>> pq;
 
    auto update_hub = [&](int v) {
        if (v == n) return;
        int deg = (int)adj[v].size();
        int k = unfin_cnt[v];
        if (k < deg) {
            double cand = (deg + known_sum[v]) / (double)(deg - k);
            if (cand + 1e-13 < hub_val[v]) {
                hub_val[v] = cand;
                pq.push({cand, 1, v});
            }
        }
    };
 
    auto finalize_vertex = [&](int u, double d) {
        if (finalized[u]) return;
        finalized[u] = true;
        dist[u] = d;
        for (int v : adj[u]) {
            if (v == n) continue;
            known_sum[v] += d;
            unfin_cnt[v]--;
            update_hub(v);
        }
    };
 
    // Base case: MIT is vertex n
    finalize_vertex(n, 0.0);
 
    // Any neighbor of n can step directly into n in 1 unit of time
    for (int u : adj[n]) {
        if (!finalized[u]) {
            dist[u] = 1.0;
            pq.push({1.0, 0, u});
        }
    }
 
    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();
 
        if (cur.type == 0) {
            int u = cur.id;
            if (finalized[u] || cur.val > dist[u] + 1e-12) continue;
            finalize_vertex(u, cur.val);
        } else {
            int v = cur.id;
            if (cur.val > hub_val[v] + 1e-12) continue;
            // Finalize v itself and all unfinalized neighbors of v
            if (!finalized[v]) {
                finalize_vertex(v, cur.val);
            }
            for (int x : adj[v]) {
                if (!finalized[x]) {
                    finalize_vertex(x, cur.val);
                }
            }
        }
        if (finalized[1]) break;
    }
 
    cout << fixed << setprecision(10) << dist[1] << "\n";
}
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}