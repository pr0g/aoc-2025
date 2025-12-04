#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day5/input.txt");
  std::vector<std::string> range_strs;
  std::vector<std::string> id_strs;
  bool midpoint = false;
  for (std::string line; std::getline(reader, line);) {
    if (line.empty()) {
      midpoint = !midpoint;
      continue;
    }
    if (!midpoint) {
      range_strs.push_back(line);
    } else {
      id_strs.push_back(line);
    }
  }

  // std::copy(
  //   range_strs.begin(), range_strs.end(),
  //   std::ostream_iterator<std::string>(std::cout, "\n"));
  // std::copy(
  //   id_strs.begin(), id_strs.end(),
  //   std::ostream_iterator<std::string>(std::cout, "\n"));

  struct range_t {
    uint64_t low;
    uint64_t high;
  };
  std::vector<range_t> ranges;
  std::transform(
    range_strs.begin(), range_strs.end(), std::back_inserter(ranges),
    [](const std::string& range_str) {
      auto mid = range_str.find('-');
      auto low = std::stoul(range_str.substr(0, mid));
      auto high = std::stoul(range_str.substr(mid + 1));
      return range_t{.low = low, .high = high};
    });
  std::vector<uint64_t> ids;
  std::transform(
    id_strs.begin(), id_strs.end(), std::back_inserter(ids),
    [](const std::string& id_str) { return std::stoul(id_str); });

  std::sort(
    ranges.begin(), ranges.end(),
    [](const range_t& lhs, const range_t& rhs) { return lhs.low < rhs.low; });

  uint64_t fresh_count = 0;
  for (const auto& id : ids) {
    for (const auto& range : ranges) {
      if (id >= range.low && id <= range.high) {
        fresh_count++;
        break;
      }
    }
  }

  uint64_t total = 0;
  range_t current_range = ranges[0];
  for (int64_t r = 1; r < ranges.size(); r++) {
    auto next_range = ranges[r];
    if (next_range.low > current_range.high) {
      total += (current_range.high - current_range.low) + (uint64_t)1;
      current_range = next_range;
    } else {
      current_range.high = std::max(next_range.high, current_range.high);
    }
  }
  total += (current_range.high - current_range.low) + (uint64_t)1;

  std::println("part 1: {}", fresh_count);
  std::println("part 2: {}", total);
}
