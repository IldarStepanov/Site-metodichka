#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

using ll = long long;
const int MAX = 1'000'000'000;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, f;
  cin >> n;
  vector<int> d(2 * n); // удвоенный массив для кругового маршрута

  cin >> f;
  if (f == 1) {
    for (int i = 0; i < n; ++i) cin >> d[i];
  } else {
    int m;
    ll x, y, z;
    cin >> m >> x >> y >> z;
    for (int i = 0; i < m; ++i) cin >> d[i];
    for (int i = m; i < n; ++i) {
      d[i] = (d[i - 2] * x + d[i - 1] * y + z) % MAX + 1;
    }
  }

  // преобразование: d'[k] = d[k] - k
  for (int i = 0; i < n; ++i) {
    d[i] -= i;
    d[i + n] = d[i] - n;
  }

  vector<int> p(2 * n);

  // префиксные максимумы для правой половины
  p[n] = d[n];
  for (int i = n + 1; i < 2 * n; ++i) {
    p[i] = max(d[i], p[i - 1]);
  }

  // суффиксные максимумы для левой половины
  p[n - 1] = d[n - 1];
  for (int i = n - 2; i >= 0; --i) {
    p[i] = max(d[i], p[i + 1]);
  }

  // поиск стартовой позиции
  int ans = p[0];
  int opt = 0;
  for (int i = 1; i < n; ++i) {
    int v = i + max(p[i], p[i + n - 1]);
    if (v < ans) {
      ans = v;
      opt = i;
    }
  }

  cout << ans << " " << opt + 1 << '\n';
  return 0;
}