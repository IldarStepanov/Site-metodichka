#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cassert>

int main() {
  std::ifstream file("data.csv");
  std::vector<int> data;
  int x;
  
  while (file >> x) {
    data.push_back(x);
  }

  long long total = 0;
  for (int num : data) { total += num; }
  
  assert(total % 3 == 0);
  long long target = total / 3;

  // Префиксные суммы
  std::vector<long long> pref(data.size() + 1, 0);
  pref[0] = data[0];
  for (size_t i = 0; i < data.size(); ++i) {
    pref[i + 1] = pref[i] + data[i];
  }

  // Поиск оптимального разбиения
  int best_A = 0, best_B = 0, best_C = 0;
  int best_diff = 1000;

  for (int A = 310; A < 360; ++A) {
    if (pref[A] != target) {
      continue;
    }
    int b_range = (1000 - A) / 2;
    for (int B = b_range - 50; B < b_range + 50; ++B) {
      if (pref[A + B] != 2 * target) {
        continue;
      }
      int C = 1000 - A - B;
      int diff = std::max({A, B, C}) - std::min({A, B, C});
      if (diff < best_diff) {
        best_diff = diff;
        best_A = A;
        best_B = B;
        best_C = C;
      }
    }
  }

  std::cout << best_A << " " << best_B << " " << best_C << std::endl;
  return 0;
}