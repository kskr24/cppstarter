#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n;
  cin >> n;

  vector<int> a(n), b(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }
  ranges::iota(b, 0);
  ranges::sort(b, ranges::greater{}, [&](int i) { return a[i]; });

  long long ans = ranges::fold_left(
      b | views::adjacent_transform<2>([](int x, int y) { return abs(x - y); }),
      static_cast<long long>(b[0]),
      plus{});

  std::cout << ans << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}