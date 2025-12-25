#include <algorithm>
#include <cassert>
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

struct coord_t {
  int64_t x;
  int64_t y;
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
  for (int i = 1; i < coords.size(); i++) {
    auto current = coords[i - 1];
    auto next = coords[i];
    outline.push_back(line_t{current, next});
  }
  outline.push_back(line_t{coords.back(), coords.front()});

  std::vector<line_t> horizontal_lines;
  std::vector<line_t> vertical_lines;
  for (const auto& line : outline) {
    if (line.begin.x == line.end.x) {
      vertical_lines.push_back(line);
    } else if (line.begin.y == line.end.y) {
      horizontal_lines.push_back(line);
    }
  }

  for (auto& vertical_line : vertical_lines) {
    auto min_y = std::min(vertical_line.begin.y, vertical_line.end.y);
    auto max_y = std::max(vertical_line.begin.y, vertical_line.end.y);
    vertical_line.begin.y = min_y;
    vertical_line.end.y = max_y;
  }

  for (auto& horizontal_line : horizontal_lines) {
    auto min_x = std::min(horizontal_line.begin.x, horizontal_line.end.x);
    auto max_x = std::max(horizontal_line.begin.x, horizontal_line.end.x);
    horizontal_line.begin.x = min_x;
    horizontal_line.end.x = max_x;
  }

  auto intersects = [](line_t horizontal, line_t vertical) {
    assert(horizontal.begin.y == horizontal.end.y);
    assert(vertical.begin.x == vertical.end.x);
    const auto vertical_x = vertical.begin.x;
    const auto horizontal_y = horizontal.begin.y;
    if (
      horizontal.begin.x <= vertical_x && horizontal.end.x >= vertical_x
      && horizontal_y >= vertical.begin.y && horizontal_y <= vertical.end.y) {
      return true;
    }
    return false;
  };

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
        {.top = {.begin = {l + 1, t + 1}, .end = {r - 1, t + 1}},
         .right = {.begin = {r - 1, t + 1}, .end = {r - 1, b - 1}},
         .bottom = {.begin = {l + 1, b - 1}, .end = {r - 1, b - 1}},
         .left = {.begin = {l + 1, t + 1}, .end = {l + 1, b - 1}},
         .area = width * height});
      if (width * height != boxes.back().area) {
        int check;
        check = 0;
      }
    }
  }

  std::sort(boxes.begin(), boxes.end(), [](const box_t& lhs, const box_t& rhs) {
    return lhs.area > rhs.area;
  });

  for (const auto& box : boxes) {
    bool intersection = false;
    if (box.area == 24) {
      int check;
      check = 0;
    }
    for (const auto line : vertical_lines) {
      bool intersects_top = intersects(box.top, line);
      bool intersects_bottom = intersects(box.bottom, line);
      if (intersects_top || intersects_bottom) {
        intersection = true;
        break;
      }
    }
    for (const auto line : horizontal_lines) {
      bool intersects_left = intersects(line, box.left);
      bool intersects_right = intersects(line, box.right);
      if (intersects_left || intersects_right) {
        intersection = true;
        break;
      }
    }
    if (!intersection) {
      std::println("part 2: {}", box.area);
      break;
    }
  }
}
