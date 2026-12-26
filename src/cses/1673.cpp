#include <bits/stdc++.h>

int main() {
  constexpr long long INF = 1e18;
  using namespace std;
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  struct Edge {
    int       a, b;
    long long w;
  };
  int n, m;
  cin >> n >> m;
  vector<Edge> edges(m);

  for (auto& [a, b, w] : edges) {
    long long x;
    cin >> a >> b >> x;
    --a;
    --b;
    w = -x; // maximise score => minimise negated weight
  }

  vector<long long> dist(n, INF);
  dist[0] = 0;

  for (int i = 0; i < n - 1; ++i) {
    bool is_modified = false;
    for (auto& [a, b, w] : edges) {
      if (dist[a] == INF) {
        continue;
      }
      if (dist[a] + w < dist[b]) {
        dist[b]     = max(-INF, dist[a] + w);
        is_modified = true;
      }
    }
    if (!is_modified) {
      break;
    }
  }

  // Any node still relaxable, or reachable from such a node, lies on/after a
  // negative cycle; n extra rounds propagate the flag along every path.
  vector<bool> affected(n, false);
  for (int i = 0; i < n-1; ++i) {
    for (auto& [a, b, w] : edges) {
      if (dist[a] == INF) {
        continue;
      }
      if (dist[a] + w < dist[b]) {
        dist[b]     = max(-INF, dist[a] + w);
        affected[b] = true;
      }
      if (affected[a]) {
        affected[b] = true;
      }
    }
  }

  if (affected[n - 1]) {
    cout << -1 << "\n";
  } else {
    cout << -dist[n - 1] << "\n";
  }
  return 0;
}