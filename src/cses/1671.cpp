#include <bits/stdc++.h>

int main() {
  using namespace std;
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;

  vector<vector<pair<int, long long>>> adj(n);
  for (int i = 0; i < m; ++i) {
    int a, b, w;
    cin >> a >> b >> w;
    // flights are one-way, so only add the forward edge
    adj[--a].emplace_back(--b, w);
  }

  using li = pair<long long, int>;
  priority_queue<li, vector<li>, greater<li>> pq;
  pq.emplace(0ll, 0);
  vector<long long> dist(n, LONG_LONG_MAX);
  dist[0] = 0;

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (d > dist[u]) {
      continue;
    }

    for (auto [v, w] : adj[u]) {
      if (w + dist[u] >= dist[v]) {
        continue;
      }
      dist[v] = dist[u] + w;
      pq.emplace(dist[v], v);
    }
  }

  //   while (!s.empty()) {
  //     auto [d, u] = *s.begin();

  //     s.erase(s.begin());

  //     for (auto& [v, w] : adj[u]) {
  //       if (w + dist[u] > dist[v]) {
  //         continue;
  //       }
  //       s.erase(s.find({dist[v], v}));
  //       dist[v] = dist[u] + w;
  //       s.insert({dist[v], v});
  //     }
  //   }

  for (int i = 0; i < n; ++i) {
    std::cout << dist[i] << " ";
  }
  std::cout << "\n";
}