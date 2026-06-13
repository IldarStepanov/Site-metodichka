#include <iostream>
#include <vector>
#include <algorithm>

using ll = long long;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, k;
  std::cin >> n >> k;
  std::vector<ll> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  ll ans = 0;

  auto solve = [&]() {
    std::vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
      pref[i + 1] = pref[i] + a[i];
    }

    std::vector<ll> pref_min(n + 1, 1e18);
    for (int i = 0; i < n; ++i) {
      pref_min[i + 1] = std::min(pref_min[i], a[i]);
    }

    std::vector<ll> suff_min(n + 1, 1e18);
    for (int i = n - 1; i >= 0; --i) {
      suff_min[i] = std::min(suff_min[i + 1], a[i]);
    }

    // Случай 1: длинный отрезок длины n - k + 1
    int long_len = n - k + 1;
    for (int start = 0; start + long_len <= n; ++start) {
      ll sum_long = pref[start + long_len] - pref[start];
      ll min_outside = std::min(pref_min[start], suff_min[start + long_len]);
      ans = std::max(ans, sum_long - min_outside);
    }

    // Случай 2: префикс как максимальный отрезок
    for (int len = 1; len <= n - 1; ++len) {
      int min_cnt = 2 + (len < n - 1);
      int max_cnt = 2 + (n - len - 1);
      if (k >= min_cnt && k <= max_cnt) {
        ans = std::max(ans, pref[len] - a[len]);
      }
    }
  };

  solve();
  // Случай 3: максимальный подотрезок правее минимального
  std::reverse(a.begin(), a.end());
  solve();

  std::cout << ans << "\n";
  return 0;
}