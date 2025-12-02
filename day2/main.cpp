#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

struct range_t {
  size_t begin;
  size_t end;
};

auto part_1(const std::vector<range_t> ranges) {
  std::vector<std::string> matching_ids;
  for (const auto& range : ranges) {
    for (size_t id = range.begin; id <= range.end; id++) {
      auto id_str = std::to_string(id);
      int repeats = 1;
      while (repeats <= id_str.size() / 2) {
        auto initial = id_str.substr(0, repeats);
        auto next = id_str.substr(repeats);
        bool matching =
          initial == next && initial.size() + next.size() == id_str.size();
        if (matching) {
          matching_ids.push_back(id_str);
        }
        repeats++;
      }
    }
  }
  return matching_ids;
}

auto part_2(const std::vector<range_t>& ranges) {
  std::vector<std::string> matching_ids;
  for (const auto& range : ranges) {
    for (size_t id = range.begin; id <= range.end; id++) {
      auto id_str = std::to_string(id);
      size_t repeats = 1;
      while (repeats <= id_str.size() / 2) {
        auto initial = id_str.substr(0, repeats);
        bool matching = true;
        for (int offset = 1; repeats * offset < id_str.size(); offset++) {
          auto next = id_str.substr(repeats * offset, repeats);
          matching &= initial == next;
        }
        if (matching) {
          matching_ids.push_back(id_str);
          break;
        }
        repeats++;
      }
    }
  }
  return matching_ids;
}

int main(int argc, char** argv) {
  std::ifstream reader("day2/input.txt");
  std::string line;
  std::getline(reader, line);
  std::vector<std::string> range_strs;
  size_t begin = 0;
  for (size_t end = line.find(','); end != std::string::npos;
       end = line.find(',', begin)) {
    range_strs.push_back(line.substr(begin, end - begin));
    begin = end + 1;
  }
  range_strs.push_back(line.substr(begin));

  std::vector<range_t> ranges;
  for (const auto& pair : range_strs) {
    size_t mid = pair.find('-');
    auto lhs = pair.substr(0, mid);
    auto rhs = pair.substr(mid + 1);
    ranges.push_back({.begin = std::stoul(lhs), .end = std::stoul(rhs)});
  }
  size_t total_p1 = 0;
  for (const auto& matched : part_1(ranges)) {
    total_p1 += std::stoul(matched);
  }
  size_t total_p2 = 0;
  for (const auto& matched : part_2(ranges)) {
    total_p2 += std::stoul(matched);
  }
  std::println("part 1: {}", total_p1);
  std::println("part 2: {}", total_p2);
}
