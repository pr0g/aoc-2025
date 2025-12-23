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

  // check if any corners (red tiles)
  // check all vertical lines against all horizontal lines (and vice versa)

  struct line_t {
    coord_t begin;
    coord_t end;
  };

  std::vector<line_t> outline;
  for (int i = 0; i < coords.size(); i++) {
    auto current = coords[i];
    auto next = coords[(i + 1) % coords.size()];
    outline.push_back(line_t{current, next});
  }

  std::vector<line_t> horizontal_lines;
  std::vector<line_t> vertical_lines;
  for (const auto& line : outline) {
    if (line.begin.x == line.end.x) {
      vertical_lines.push_back(line);
    } else if (line.begin.y == line.end.y) {
      horizontal_lines.push_back(line);
    }
  }

  std::println("all: {}", lines.size());
  std::println("horizontal: {}", horizontal_lines.size());
  std::println("vertical: {}", vertical_lines.size());

  struct box_t {
    line_t top;
    line_t bottom;
    line_t left;
    line_t right;
    int64_t area;
  };

  std::vector<box_t> boxes;
  for (int i = 0; i < coords.size(); i++) {
    for (int j = i + 1; j <= coords.size(); j++) {
      auto current = coords[i];
      auto next = coords[j % coords.size()];
      int64_t width = std::abs(current.x - next.x) + (uint64_t)1;
      int64_t height = std::abs(current.y - next.y) + (uint64_t)1;
      auto t = std::min(current.y, next.y);
      auto r = std::max(current.x, next.x);
      auto b = std::max(current.y, next.y);
      auto l = std::min(current.x, next.x);
      boxes.push_back(
        {.top = {.begin = {l, t}, .end = {r, t}},
         .right = {.begin = {r, t}, .end = {r, b}},
         .bottom = {.begin = {r, b}, .end = {l, b}},
         .left = {.begin = {l, b}, .end = {l, t}},
         .area = ((r - l) + int64_t{1}) * ((b - t) + int64_t{1})});
      if (width * height != boxes.back().area) {
        int check;
        check = 0;
      }
    }
  }

  std::sort(boxes.begin(), boxes.end(), [](const box_t& lhs, const box_t& rhs) {
    return lhs.area > rhs.area;
  });

  std::println("test: {}", boxes[0].area);

  auto lines_intersect_p = [](
                             const line_t& horizontal, const line_t& vertical) {
    auto h_begin_x = std::min(horizontal.begin.x, horizontal.end.x);
    auto h_end_x = std::max(horizontal.begin.x, horizontal.end.x);
    auto h_y = horizontal.begin.y;
    auto v_begin_y = std::min(vertical.begin.y, vertical.end.y);
    auto v_end_y = std::max(vertical.begin.y, vertical.end.y);
    auto v_x = vertical.begin.x;
    if (v_x > h_begin_x && v_x < h_end_x && h_y > v_begin_y && h_y < v_end_y) {
      return true;
    }
    return false;
  };

  auto lines_intersect_h = [](const line_t& h1, const line_t& h2) {
    if (h1.begin.y != h2.begin.y) {
      return false;
    }
    // if (h1.begin.x == h2.begin.x && h1.end.x == h2.end.x) {
    //   return false;
    // }
    auto h1_l = std::min(h1.begin.x, h1.end.x);
    auto h1_r = std::max(h1.begin.x, h1.end.x);
    auto h2_l = std::min(h2.begin.x, h2.end.x);
    auto h2_r = std::max(h2.begin.x, h2.end.x);
    if (h1_l < h2_l) {
      return h1_r > h2_l;
    }
    if (h2_l < h1_l) {
      return h2_r > h1_l;
    }
    // if (h1_l == h2_l) {
    //   return h1_r > h2_r || h2_r > h1_r;
    // }
    return false;
  };

  auto lines_intersect_v = [](const line_t& v1, const line_t& v2) {
    if (v1.begin.x != v2.begin.x) {
      return false;
    }
    // if (v1.begin.y == v2.begin.y && v1.end.y == v2.end.y) {
    //   return false;
    // }
    auto v1_t = std::min(v1.begin.y, v1.end.y);
    auto v1_b = std::max(v1.begin.y, v1.end.y);
    auto v2_t = std::min(v2.begin.y, v2.end.y);
    auto v2_b = std::max(v2.begin.y, v2.end.y);
    if (v1_t < v2_t) {
      return v1_b > v2_t;
    }
    if (v2_t < v1_t) {
      return v2_b > v1_t;
    }
    // if (v1_t == v2_t) {
    //   return v1_b > v2_b || v2_b > v1_b;
    // }
    return false;
  };

  {
    line_t lhs = {.begin = {5, 5}, .end = {10, 5}};
    line_t rhs = {.begin = {6, 5}, .end = {11, 5}};
    auto res = lines_intersect_h(lhs, rhs); // false
    int check;
    check = 0;
  }

  int64_t part_2 = 0;
  for (const auto& box : boxes) {
    bool valid = true;
    for (const auto vl : vertical_lines) {
      if (
        lines_intersect_p(box.top, vl) || lines_intersect_p(box.bottom, vl)
        || lines_intersect_v(box.left, vl)
        || lines_intersect_v(box.right, vl)) {
        valid = false;
        break;
      }
    }
    for (const auto hl : horizontal_lines) {
      if (
        lines_intersect_p(hl, box.left) || lines_intersect_p(hl, box.right)
        || lines_intersect_h(box.top, hl)
        || lines_intersect_h(box.bottom, hl)) {
        valid = false;
        break;
      }
    }
    auto extended_tl = line_t{box.top.begin, coord_t{box.top.begin.y, 1000000}};
    auto extended_tr = line_t{box.top.end, coord_t{box.top.begin.y, 1000000}};
    auto extended_bl =
      line_t{box.bottom.begin, coord_t{box.bottom.begin.y, 1000000}};
    auto extended_br =
      line_t{box.bottom.end, coord_t{box.bottom.end.y, 1000000}};

    for (const auto el : {extended_tl, extended_tr, extended_bl, extended_br}) {
      auto hits = 0;
      for (const auto l : vertical_lines) {
        if (lines_intersect_p(el, l)) {
          hits++;
        }
      }
      if ((hits & 1) == 0) {
        valid = false;
        break;
      }
    }

    if (valid) {
      part_2 = box.area;
      break;
    }
  }

  std::println("part 2: {}", part_2);

  // if the point is inside the box
  // box side has to be fully 'contained' within a side

  // use poisson disk sampling
  // do raycast of every point, check line intersection against every
  // line/edge only keep points outside area create aabbs, if any points are
  // contained within aabb, must be outside

  {
    line_t lhs = {.begin = {1, 1}, .end = {10, 1}};
    line_t rhs = {.begin = {5, 1}, .end = {10, 1}};
    auto res = lines_intersect_p(lhs, rhs); // false
    int check;
    check = 0;
  }

  {
    line_t lhs = {.begin = {1, 1}, .end = {10, 1}};
    line_t rhs = {.begin = {5, 1}, .end = {5, 3}};
    auto res = lines_intersect_p(lhs, rhs); // false
    int check;
    check = 0;
  }

  {
    line_t lhs = {.begin = {1, 1}, .end = {10, 1}};
    line_t rhs = {.begin = {5, 0}, .end = {5, 3}};
    auto res = lines_intersect_p(lhs, rhs); // true
    int check;
    check = 0;
  }

  {
    line_t lhs = {.begin = {1, 5}, .end = {10, 5}};
    line_t rhs = {.begin = {5, 0}, .end = {5, 5}};
    auto res = lines_intersect_p(lhs, rhs); // false
    int check;
    check = 0;
  }
}
