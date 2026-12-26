#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n;
  cin >> n;
  int ans = INT_MAX;

  for (int i = 0; i < n; ++i) {
    int a;
    cin >> a;

    if ((a - 2) % 3 != 0) {
      ans = min(ans, a);
    }
  }

  if (ans == INT_MAX) {
    std::cout << "-1\n";
    return;
  }
  std::cout << ans << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}