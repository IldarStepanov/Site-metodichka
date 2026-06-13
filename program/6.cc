#include <iostream>
#include <vector>
#include <algorithm>

struct Game {
  int id, l, r;
};

int main() {
  // Настройка быстрого ввода-вывода
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n, t;
  std::cin >> n >> t;

  std::vector<Game> games(n);
  for (int i = 0; i < n; ++i) {
    games[i].id = i + 1;
    std::cin >> games[i].l >> games[i].r;
  }

  // Жадный алгоритм слева направо
  std::vector<Game> games_sorted_end = games;
  std::sort(games_sorted_end.begin(), games_sorted_end.end(), [](const Game& a, const Game& b) {
    return a.r < b.r;
  });

  std::vector<int> min_end_time = {0}; // перфиксный оптимум
  std::vector<int> min_end_game = {0};
  std::vector<int> prev_game(n + 1, 0);

  for (const auto& game : games_sorted_end) {
    if (game.l >= min_end_time.back()) {
      prev_game[game.id] = min_end_game.back();
      min_end_time.push_back(game.r);
      min_end_game.push_back(game.id);
    }
  }

  // Жадный алгоритм справа налево
  const int INF = 2000000000;
  std::vector<Game> games_sorted_beg = games;
  std::sort(games_sorted_beg.begin(), games_sorted_beg.end(), [](const Game& a, const Game& b) {
    return a.l > b.l;
  });

  std::vector<int> max_begin_time = {INF}; // суффиксный оптимум
  std::vector<int> max_begin_game = {0};
  std::vector<int> next_game(n + 1, 0);

  for (const auto& game : games_sorted_beg) {
    if (game.r <= max_begin_time.back()) {
      next_game[game.id] = max_begin_game.back();
      max_begin_time.push_back(game.l);
      max_begin_game.push_back(game.id);
    }
  }

  // Поиск оптимального перерыва двумя указателями
  int ans_m = -1;
  int game_before_break = 0;
  int game_after_break = 0;
  int j = max_begin_time.size() - 1;

  for (int i = 1; i < static_cast<int>(min_end_time.size()); ++i) {
    while (max_begin_time[j] - min_end_time[i] < t) {
      j--;
    }
    if (j > 0 && i + j > ans_m) {
      ans_m = i + j;
      game_before_break = min_end_game[i];
      game_after_break = max_begin_game[j];
    }
  }

  std::cout << ans_m << "\n";
  if (ans_m > 0) {
    std::vector<int> ans;
    int curr = game_before_break;
    while (curr) {
      ans.push_back(curr);
      curr = prev_game[curr];
    }
    std::reverse(ans.begin(), ans.end());

    curr = game_after_break;
    while (curr) {
      ans.push_back(curr);
      curr = next_game[curr];
    }

    for (size_t i = 0; i < ans.size(); ++i) {
      std::cout << ans[i] << (i + 1 == ans.size() ? "" : " ");
    }
    std::cout << "\n";
  }

  return 0;
}