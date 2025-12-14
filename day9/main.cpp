#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

template<class T>
void hash_combine(std::size_t& seed, const T& v) {
  std::hash<T> hasher;
  seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

struct coord_t {
  int64_t x;
  int64_t y;
};

struct coord_hash_t {
  size_t operator()(const coord_t& p) const {
    size_t seed = 0;
    hash_combine(seed, p.x);
    hash_combine(seed, p.y);
    return seed;
  }
};

struct coord_equals_t {
  size_t operator()(const coord_t& lhs, const coord_t& rhs) const {
    return lhs.x == rhs.x && lhs.y == rhs.y;
  }
};

int main(int argc, char** argv) {
  std::ifstream reader("day9/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  std::vector<coord_t> coords;
  for (const auto line : lines) {
    auto coord = line | std::views::split(',')
               | std::views::transform([](const auto&& rng) {
                   std::string_view sv(rng.begin(), rng.end());
                   return std::stoul(std::string(sv));
                 })
               | std::ranges::to<std::vector<int64_t>>();
    coords.push_back(coord_t{coord[0], coord[1]});
  }

  {
    int64_t area = 0;
    for (int i = 0; i < coords.size(); i++) {
      for (int j = i + 1; j < coords.size(); j++) {
        auto a = coords[i];
        auto b = coords[j];
        int64_t width = std::abs(a.x - b.x) + (uint64_t)1;
        int64_t height = std::abs(a.y - b.y) + (uint64_t)1;
        area = std::max(width * height, area);
      }
    }
    std::println("part 1: {}", area);
  }

  struct line_t {
    coord_t begin;
    coord_t end;
  };

  // int64_t min_x = std::numeric_limits<int64_t>::max();
  // int64_t min_y = std::numeric_limits<int64_t>::max();
  // int64_t max_x = std::numeric_limits<int64_t>::min();
  // int64_t max_y = std::numeric_limits<int64_t>::min();

  std::vector<line_t> outline;
  for (int i = 0; i < coords.size(); i++) {
    auto current = coords[i];
    auto next = coords[(i + 1) % coords.size()];
    outline.push_back(line_t{current, next});
    // coord_display.insert({current, '#'});
    // min_x = std::min(min_x, current.x);
    // min_y = std::min(min_y, current.y);
    // max_x = std::max(max_x, current.x);
    // max_y = std::max(max_y, current.y);
  }

  int64_t area = 0;
  for (int i = 0; i < coords.size(); i++) {
    for (int j = i + 1; j < coords.size(); j++) {
      auto a = coords[i];
      auto b = coords[j];

      int64_t width = std::abs(a.x - b.x) + (uint64_t)1;
      int64_t height = std::abs(a.y - b.y) + (uint64_t)1;
      area = std::max(width * height, area);
    }
  }

  // max_x -= min_x;
  // max_y -= min_y;
  // for (auto& coord : coord_display) {
  //   coord.y -= min_y;
  //   coord.y -= min_y;
  // }

  // if there is an intersection, and the lines aren't contained

  // for (int y = 0; y <= max_y; y++) {
  //   for (int x = 0; x <= max_x; x++) {
  //     auto adjusted_coord = coord_t{.x = x + min_x, .y = y + min_y};
  //     if (coords.contains(adjusted_coord)) {
  //       std::print("{}", '#');
  //     } else {
  //       std::print("{}", '.');
  //     }
  //   }
  //   std::cout << '\n';
  // }
}
