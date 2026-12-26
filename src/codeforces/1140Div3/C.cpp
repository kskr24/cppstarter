#include <bits/stdc++.h>

using namespace std;

void solve() {
  int       n;
  long long x;
  cin >> n >> x;

  vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }
  long long min_needed = a[0];
  string    s          = "-";
  for (int i = 1; i < n; ++i) {
    if (min_needed <= a[i]) {
      min_needed = a[i];
      s += '-';
      continue;
    }

    long long add{a[i] + x};
    long long mul{a[i] * x};
    if (add < min_needed && mul < min_needed) {
      std::cout << "-1" << "\n";
      return;
    }

    const bool add_ok  = add >= min_needed;
    const bool mul_ok  = mul >= min_needed;
    const bool use_add = add_ok && (!mul_ok || add <= mul);
    s += use_add ? '+' : '*';
    min_needed = use_add ? add : mul;
  }
  std::cout << s << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}