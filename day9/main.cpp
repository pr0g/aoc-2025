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
  std::unordered_set<coord_t, coord_hash_t, coord_equals_t> coords;
  for (const auto line : lines) {
    auto coord = line | std::views::split(',')
               | std::views::transform([](const auto&& rng) {
                   std::string_view sv(rng.begin(), rng.end());
                   return std::stoul(std::string(sv));
                 })
               | std::ranges::to<std::vector<int64_t>>();
    coords.insert(coord_t{coord[0], coord[1]});
  }
  auto coords_v = std::vector<coord_t>(coords.begin(), coords.end());
  // for (const auto& coord : coords) {
  //   std::println("{},{}", coord.x, coord.y);
  // }

  // int64_t min_y = std::numeric_limits<int64_t>::max();
  // int64_t max_x = std::numeric_limits<int64_t>::min();
  // int64_t max_y = std::numeric_limits<int64_t>::min();

  std::vector<coord_t> leftmost;
  int64_t min_x = std::numeric_limits<int64_t>::max();
  for (const auto& coord : coords) {
    if (coord.x < min_x) {
      leftmost.clear();
      leftmost.push_back(coord);
      min_x = coord.x;
    } else if (coord.x == min_x) {
      leftmost.push_back(coord);
    }
  }

  std::vector<coord_t> rightmost;
  int64_t max_x = std::numeric_limits<int64_t>::min();
  for (const auto& coord : coords) {
    if (coord.x > max_x) {
      rightmost.clear();
      rightmost.push_back(coord);
      max_x = coord.x;
    } else if (coord.x == max_x) {
      rightmost.push_back(coord);
    }
  }

  std::vector<coord_t> bottommost;
  int64_t max_y = std::numeric_limits<int64_t>::min();
  for (const auto& coord : coords) {
    if (coord.y > max_y) {
      bottommost.clear();
      bottommost.push_back(coord);
      max_y = coord.y;
    } else if (coord.y == max_y) {
      bottommost.push_back(coord);
    }
  }

  std::vector<coord_t> topmost;
  int64_t min_y = std::numeric_limits<int64_t>::min();
  for (const auto& coord : coords) {
    if (coord.y < min_y) {
      topmost.clear();
      topmost.push_back(coord);
      min_y = coord.y;
    } else if (coord.y == min_y) {
      topmost.push_back(coord);
    }
  }

  std::vector<coord_t> all;
  all.insert(all.end(), leftmost.begin(), leftmost.end());
  all.insert(all.end(), rightmost.begin(), rightmost.end());
  all.insert(all.end(), topmost.begin(), topmost.end());
  all.insert(all.end(), bottommost.begin(), bottommost.end());

  int64_t area = 0;
  for (int i = 0; i < coords_v.size(); i++) {
    for (int j = i + 1; j < coords_v.size(); j++) {
      auto a = coords_v[i];
      auto b = coords_v[j];
      int64_t width = std::abs(a.x - b.x) + (uint64_t)1;
      int64_t height = std::abs(a.y - b.y) + (uint64_t)1;
      area = std::max(width * height, area);
    }
  }

  int n;
  n = 0;

  std::println("part 1: {}", area);

  //  else if (coord.x > max_x) {
  //     max_x = coord.x;
  //     max_y = coord.y;
  //   }
  // int64_t width = (max_x - min_x) + 1;
  // int64_t height = (max_y - min_y) + 1;
  // std::println("part 1: {}", width * height);
}
