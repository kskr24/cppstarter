#include <bits/stdc++.h>

int first, last;

bool dfs(const std::vector<std::vector<int>>& adj,
         std::vector<int>&                    visited,
         std::vector<int>&                    par,
         int                                  u,
         int                                  p) {
  visited[u] = 1;
  for (auto v : adj[u]) {
    // cyclic check on undirected graph
    if (v == p) {
      continue;
    }
    // back edge found
    if (visited[v]) {
      last  = u;
      first = v;
      return true;
    }
    par[v] = u;
    if (dfs(adj, visited, par, v, u)) {
      return true;
    }
  }
  return false;
}

int main() {
  using namespace std;
  int n, m;
  cin >> n >> m;
  vector<vector<int>> adj(n);
  vector<int>         visited(n, 0);
  vector<int>         par(n, -1);

  for (auto i{0}; i < m; ++i) {
    int a, b;
    cin >> a >> b;
    adj[--a].push_back(--b);
    adj[b].push_back(a);
  }
  bool is_cyclic = false;
  for (auto i{0}; i < n; ++i) {
    if (!visited[i]) {
      is_cyclic = dfs(adj, visited, par, i, -1);
    }
    if (is_cyclic) {
      break;
    }
  }
  if (!is_cyclic) {
    std::cout << "IMPOSSIBLE\n";
    return 0;
  }
  vector<int> ans{first};
  for (auto v{last}; v != first; v = par[v]) {
    ans.push_back(v);
  }
  ans.push_back(first);

  std::cout << ans.size() << "\n";
  for (auto v : ans) {
    std::cout << v + 1 << " ";
  }
  std::cout << "\n";
}