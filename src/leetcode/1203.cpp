#include <iostream>
#include <map>
#include <queue>
#include <ranges>
#include <vector>
using namespace std;

class Solution {
private:
  std::optional<vector<int>> topsort(const vector<vector<int>>& adj,
                                     vector<int>                indeg) {
    const int   cnt = static_cast<int>(adj.size());
    queue<int>  q;
    vector<int> order;
    order.reserve(cnt);

    for (int v : views::iota(0, cnt)) {
      if (indeg[v] == 0) {
        q.push(v);
      }
    }

    while (!q.empty()) {
      int u = q.front();
      q.pop();
      order.push_back(u);
      for (int v : adj[u]) {
        if (--indeg[v] == 0) {
          q.push(v);
        }
      }
    }
    if (std::cmp_not_equal(order.size(), cnt)) {
      return nullopt;
    }
    return order;
  }

public:
  vector<int> sortItems(int                  n,
                        int                  m,
                        vector<int>&         group,
                        vector<vector<int>>& beforeItems) {
    auto grp = group; // don't mutate the caller's input
    for (int& g : grp) {
      if (g == -1)
        g = m++;
    }

    vector<vector<int>> group_adj(m), elem_adj(n);
    vector<int> group_indeg(m), elem_indeg(n); // value-initialized to 0 already
    for (const auto& [i, deps] : views::enumerate(beforeItems)) {
      for (int j : deps) {
        elem_adj[j].push_back(static_cast<int>(i));
        ++elem_indeg[i];
        if (grp[j] != grp[i]) {
          group_adj[grp[j]].push_back(grp[i]);
          ++group_indeg[grp[i]];
        }
      }
    }

    auto group_order = topsort(group_adj, std::move(group_indeg));
    auto elem_order  = topsort(elem_adj, std::move(elem_indeg));

    if (!group_order || !elem_order) {
      return {};
    }

    vector<vector<int>> by_group(m);
    for (int i : *elem_order) {
      by_group[grp[i]].push_back(i);
    }

    vector<int> ans;
    ans.reserve(n);

    for (auto g : *group_order) {
      ans.insert(ans.end(), by_group[g].begin(), by_group[g].end());
    }

    return ans;
  }
};
int main() {
  int                 n           = 8;
  int                 m           = 2;
  vector<int>         group       = {-1, -1, 1, 0, 0, 1, 0, -1};
  vector<vector<int>> beforeItems = {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};
  Solution            s;
  auto                v = s.sortItems(n, m, group, beforeItems);
}