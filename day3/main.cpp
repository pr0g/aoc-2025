#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day3/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  std::vector<std::string> number_strs;
  for (const auto& line : lines) {
    int l = 0;
    int r = 1;
    for (int next = 1; next < line.size(); next++) {
      auto digit_l = std::stoi(std::string(1, line[l]));
      auto digit_r = std::stoi(std::string(1, line[r]));
      int next_digit = std::stoi(std::string(1, line[next]));
      if (next_digit > digit_l && next < line.size() - 1) {
        l = next;
        r = next + 1;
      } else if (next_digit > digit_r) {
        r = next;
      }
    }
    number_strs.push_back(std::string({line[l], line[r]}));
  }
  const auto part_1 = std::accumulate(
    number_strs.begin(), number_strs.end(), (size_t)0,
    [](size_t acc, const auto& number) { return acc + std::stoul(number); });
  std::println("part 1: {}", part_1);
}
