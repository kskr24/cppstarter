#include <functional>
#include <queue>
#include <set>
#include <utility>
#include <vector>

#include "IndexMinPQ.hpp"

class Graph {
public:
  int                                           V;
  std::vector<std::vector<std::pair<int, int>>> adj;
  void                                          dijkstra1(int s);
  void                                          dijkstra2(int s);
  void                                          dijkstra4(int s);
  void                                          bellman_ford(int s);
  void                                          articulate_points();
  static constexpr int                          INF = 1e9;
};

void Graph::dijkstra1(int s) {
  std::vector<int> dist(V, INF);
  dist[s] = 0;

  std::set<std::pair<int, int>> pq;

  for (int i = 0; i < V; ++i) {
    pq.emplace(dist[i], i);
  }

  while (!pq.empty()) {
    auto [d, u] = *pq.begin();
    pq.erase(pq.begin());
    for (auto& [w, v] : adj[u]) {
      if (dist[v] <= dist[u] + w) {
        continue;
      }
      pq.erase(pq.find({dist[v], v}));
      dist[v] = dist[u] + w;
      pq.emplace(dist[v], v);
    }
  }
}

void Graph::dijkstra2(int s) {
  using ii = std::pair<int, int>;
  std::vector<int>                                           dist(V, INF);
  std::priority_queue<ii, std::vector<ii>, std::greater<ii>> pq;
  pq.push({0, s});

  while (!pq.empty()) {
    auto& [d, u] = pq.top();
    pq.pop();
    if (dist[u] < d) {
      continue;
    }

    for (auto& [w, v] : adj[u]) {
      if (dist[v] < dist[u] + w) {
        continue;
      }
      dist[v] = dist[u] + w;
      pq.emplace(dist[v], v);
    }
  }
}

void Graph::dijkstra4(int s) {
  std::vector<int> dist(V, INF);
  dist[s] = 0;

  IndexMinPQ pq(V);
  pq.push(s, 0);

  while (!pq.empty()) {
    auto [d, u] = pq.pop_min();
    for (auto& [w, v] : adj[u]) {
      if (dist[u] + w >= dist[v]) {
        continue;
      }
      dist[v] = dist[u] + w;
      if (pq.contains(v)) {
        pq.decrease_key(v, dist[v]);
      } else {
        pq.push(v, dist[v]);
      }
    }
  }
}

void Graph::bellman_ford(int s) {
  std::vector<int> dist(V, INF);
  dist[s] = 0;

  for (int i = 0; i < V - 1; ++i) {
    int modified = false;
    for (int u = 0; u < V; ++u) {
      if (dist[u] != INF) {
        for (auto& [w, v] : adj[u]) {
          if (dist[v] <= dist[u] + w) {
            continue;
          }
          dist[v]  = dist[u] + w;
          modified = true;
        }
      }
    }
    if (!modified) {
      break;
    }
  }

  bool hasNegativeCycle = false;
  for (auto u{0}; u < V && !hasNegativeCycle; ++u) {
    if (dist[u] != INF) {
      continue;
    }
    for (auto& [w, v] : adj[u]) {
      if (dist[v] > dist[u] + w) {
        hasNegativeCycle = true;
      }
    }
  }
}

void Graph::articulate_points() { int Time = 0; }
