#include <bits/stdc++.h>

constexpr std::array<int, 4>  kr{-1, 1, 0, 0};
constexpr std::array<int, 4>  kc{0, 0, -1, 1};
constexpr std::array<char, 4> dir{'U', 'D', 'L', 'R'};
int                           n, m;

bool is_boundary_cell(int r, int c) {
  return (r == 0 || r == n - 1 || c == 0 || c == m - 1);
}

int main() {
  using namespace std;
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> m;

  vector<string> grid(n);
  for (int i = 0; i < n; ++i) {
    cin >> grid[i];
  }

  // for each cell calculate the minimum time needed by a monster to reach there
  // this could be done with a bfs call as each step take one unit of time.
  // flat (row-major) arrays are used instead of vector<vector<int>> to avoid
  // the per-row heap allocations and pointer-chasing that caused the TLE.

  const int             sz = n * m;
  vector<int>           dp(sz, 1e9);
  queue<pair<int, int>> q;
  int                   sr, sc, dr, dc;
  // base cases
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (grid[i][j] == 'A') {
        sr = i;
        sc = j;
      } else if (grid[i][j] == 'M') {
        q.emplace(i, j);
        dp[i * m + j] = 0;
      }
    }
  }

  if (is_boundary_cell(sr, sc)) {
    std::cout << "YES\n0\n";
    return 0;
  }

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();

    for (auto k{0}; k < 4; ++k) {
      int nr = r + kr[k];
      int nc = c + kc[k];

      if (nr < 0 || nr >= n || nc < 0 || nc >= m || grid[nr][nc] == '#') {
        continue;
      }

      if (dp[nr * m + nc] > dp[r * m + c] + 1) {
        dp[nr * m + nc] = dp[r * m + c] + 1;
        q.emplace(nr, nc);
      }
    }
  }

  // start bfs again and see how long it takes to reach a boundary edge as long
  // as time taken to reach an intermediate cell is at least 2 more than the
  // time taken by a monster to reach that cell we are safe. A gap of 2 suggests
  // that the current cell does not share a boundary with a cell that has
  // monsters in it.

  constexpr int time_inf = 1e9 + 7;
  vector<int>   time(sz, time_inf);
  vector<int>   par(sz);
  bool          flag = false;
  q.emplace(sr, sc);
  time[sr * m + sc] = 0;

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop();

    // have we reached a safe value;
    if (is_boundary_cell(r, c)) {
      dr   = r;
      dc   = c;
      flag = true;
      break;
    }
    // explore now
    for (auto k{0}; k < 4; ++k) {
      int nr = r + kr[k];
      int nc = c + kc[k];

      if (nr < 0 || nr >= n || nc < 0 || nc >= m || grid[nr][nc] == '#') {
        continue;
      }

      if (dp[nr * m + nc] > time[r * m + c] + 1) {
        if (time[nr * m + nc] > time[r * m + c] + 1) {
          par[nr * m + nc]  = k;
          time[nr * m + nc] = time[r * m + c] + 1;
          q.emplace(nr, nc);
        }
      }
    }
  }

  if (!flag) {
    std::cout << "NO";
    return 0;
  }

  string path;
  for (int r = dr, c = dc; r != sr || c != sc;) {
    int k = par[r * m + c];
    path.push_back(dir[k]);
    r -= kr[k];
    c -= kc[k];
  }
  reverse(path.begin(), path.end());
  std::cout << "YES\n" << path.length() << "\n" << path << "\n";
  return 0;
}