#include <iostream>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false); std::cin.tie(NULL);

  int n;
  std::cin >> n;

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  // подсчёт количества элементов, равных i
  std::vector<int> cnt(n + 1, 0);
  for (int elem : a) {
    cnt[elem] += 1;
  }

  // теперь это количество элементов, не превосходящих i
  for (int i = 1; i <= n; ++i) {
    cnt[i] += cnt[i - 1];
  }

  int rec = 0;  // текущий рекорд
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] > rec) {
      int new_rec = a[i];  // новое значение рекорда
      for (int k = rec + 1; k <= new_rec; ++k) {
        std::cout << cnt[k - 1] - (n - 1 - i) << "\n";
      }
      rec = new_rec;
    }
  }

  // нули для всех оставшихся
  for (int i = rec + 1; i <= n; ++i) {
    std::cout << 0 << "\n";
  }

  return 0;
}