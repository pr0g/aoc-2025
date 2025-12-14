#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day12/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }

  std::vector<std::vector<std::string>> input;
  input = lines | std::views::split(std::string())
        | std::ranges::to<std::vector<std::vector<std::string>>>();

  std::unordered_map<int, std::vector<std::string>> shapes;

  // for (const auto& group : input) {
  //   for (const auto element : group) {
  //     std::println("{}", element);
  //   }
  //   std::println();
  // }

  int i = 0;
  for (const auto& group : input | std::views::take(input.size() - 1)) {
    std::vector<std::string> shape;
    for (const auto element : group | std::views::drop(1)) {
      shape.push_back(element);
    }
    shapes.insert({i++, shape});
  }

  std::unordered_map<int, int> shape_sizes;
  for (const auto shape : shapes) {
    int64_t count = 0;
    for (const auto& row : shape.second) {
      for (const auto c : row) {
        if (c == '#') {
          count++;
        }
      }
    }
    shape_sizes.insert({shape.first, count});
  }

  // for (const auto& shape : shapes) {
  //   for (const auto& row : shape.second) {
  //     std::println("{}", row);
  //   }
  //   std::println();
  // }

  struct dimensions_t {
    int64_t width;
    int64_t length;
  };

  struct region_t {
    dimensions_t dimensions;
    std::vector<int64_t> presents;
  };

  std::vector<region_t> regions;
  auto regions_presents_str = input.back();
  for (const auto& region_presents_str : regions_presents_str) {
    // std::println("{}", region_presents_str);
    auto separator = region_presents_str.find(':');
    auto region_str = region_presents_str.substr(0, separator);
    // std::println("{}", region_str);
    auto dimensions = region_str | std::views::split('x')
                    | std::views::transform([](const auto&& number) {
                        std::string_view sv(number.begin(), number.end());
                        return std::stoul(std::string(sv));
                      })
                    | std::ranges::to<std::vector<int64_t>>();
    auto present_counts_str = region_presents_str.substr(separator + 2);
    auto present_counts = present_counts_str | std::views::split(' ')
                        | std::views::transform([](const auto&& number) {
                            std::string_view sv(number.begin(), number.end());
                            return std::stoul(std::string(sv));
                          })
                        | std::ranges::to<std::vector<int64_t>>();
    regions.push_back(
      region_t{
        .dimensions = {.width = dimensions[0], .length = dimensions[1]},
        .presents = present_counts});
  }

  int64_t regions_that_fit = 0;
  for (const auto& region : regions) {
    const auto area = region.dimensions.length * region.dimensions.width;
    int present_area = 0;
    for (int i = 0; i < region.presents.size(); i++) {
      auto c = region.presents[i] * shape_sizes.find(i)->second;
      present_area += c;
    }
    if (present_area < area) {
      regions_that_fit++;
    }
  }

  std::println("part 1: {}", regions_that_fit);
}
