#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day2/input.txt");
  std::string line;
  std::getline(reader, line);
  // std::println("{}", line);
  std::vector<std::string> range_strs;

  size_t begin = 0;
  for (size_t end = line.find(','); end != std::string::npos;
       end = line.find(',', begin)) {
    range_strs.push_back(line.substr(begin, end - begin));
    begin = end + 1;
  }
  range_strs.push_back(line.substr(begin));
  struct range_t {
    size_t begin;
    size_t end;
  };
  std::vector<range_t> ranges;
  for (const auto& pair : range_strs) {
    size_t mid = pair.find('-');
    auto lhs = pair.substr(0, mid);
    auto rhs = pair.substr(mid + 1);
    ranges.push_back({.begin = std::stoul(lhs), .end = std::stoul(rhs)});
  }
  std::vector<std::string> matching_ids;
  for (const auto& range : ranges) {
    // std::println("{}-{}", range.begin, range.end);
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
  size_t total = 0;
  for (const auto& matched : matching_ids) {
    // std::println("{}", matched);
    total += std::stoul(matched);
  }
  // std::println("part 1: {}", total);
  std::println("part 2: {}", total);
}
