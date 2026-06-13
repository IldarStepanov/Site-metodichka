#include <iostream>
#include <vector>
#include <cstdlib>

int main() {
  std::ios_base::sync_with_stdio(false); std::cin.tie(NULL);

  int n;
  std::cin >> n;

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> pref_min(n, 0);
  std::vector<int> suf_max(n, 0);

  // Индексы минимумов на префиксе
  pref_min[0] = 0;
  for (int i = 1; i < n; ++i) {
    if (a[i] < a[pref_min[i - 1]]) {
      pref_min[i] = i;
    } else {
      pref_min[i] = pref_min[i - 1];
    }
  }

  // Индексы максимумов на суффиксе
  suf_max[n - 1] = n - 1;
  for (int k = n - 2; k >= 0; --k) {
    if (a[k] > a[suf_max[k + 1]]) {
      suf_max[k] = k;
    } else {
      suf_max[k] = suf_max[k + 1];
    }
  }

  // Поиск подходящей тройки
  for (int j = 1; j < n - 1; ++j) {
    int i = pref_min[j - 1];
    int k = suf_max[j + 1];
    if (a[i] < a[j] && a[j] < a[k]) {
      std::cout << i + 1 << " " << j + 1 << " " << k + 1 << "\n";
      return 0;
    }
  }

  std::cout << 0 << "\n";

  return 0;
}
