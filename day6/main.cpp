#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day6/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  {
    std::vector<std::vector<std::string>> all_numbers;
    for (int i = 0; i < lines.size(); i++) {
      std::vector<std::string> numbers;
      auto line = std::string_view(lines[i].begin(), lines[i].end());
      std::string::size_type offset = line.find_first_not_of(' ');
      while (true) {
        auto next_space_pos = line.find(' ', offset);
        if (next_space_pos == std::string::npos) {
          if (offset != std::string::npos) {
            auto final_word = line.substr(offset);
            numbers.push_back(std::string(final_word));
          }
          break;
        }
        auto next_word = line.substr(offset, next_space_pos - offset);
        numbers.push_back(std::string(next_word));
        offset = next_space_pos;
        auto next_word_pos = line.find_first_not_of(' ', offset);
        offset = next_word_pos;
      }
      all_numbers.push_back(std::move(numbers));
    }
    std::vector<std::vector<std::string>> all_numbers_transposed(
      all_numbers.back().size(), std::vector<std::string>(all_numbers.size()));
    for (int i = 0; i < all_numbers.size(); i++) {
      for (int n = 0; n < all_numbers.back().size(); n++) {
        all_numbers_transposed[n][i] = all_numbers[i][n];
      }
    }
    uint64_t all_total = 0;
    for (const auto& numbers : all_numbers_transposed) {
      uint64_t total = numbers.back() == "*" ? 1 : 0;
      for (int n = 0; n < numbers.size() - 1; n++) {
        if (numbers.back() == "*") {
          total *= std::stoul(numbers[n]);
        } else {
          total += std::stoul(numbers[n]);
        }
      }
      all_total += total;
    }
    std::println("part 1: {}", all_total);
  }

  ///

  {
    std::vector<std::vector<std::string>> all_numbers;

    std::string::size_type min_offset = 0;
    std::string::size_type max_offset = 0;

    while (true) {
      if (min_offset == 0 && max_offset == std::string::npos) {
        break;
      }
      for (int i = 0; i < lines.size() - 1; i++) {
        const auto line = std::string_view(lines[i].begin(), lines[i].end());
        std::string::size_type offset = line.find_first_not_of(' ', min_offset);
        min_offset = std::min(offset, min_offset);
      }

      for (int i = 0; i < lines.size() - 1; i++) {
        const auto line = std::string_view(lines[i].begin(), lines[i].end());
        std::string::size_type offset = line.find(' ', min_offset);
        max_offset = std::max(offset, max_offset);
      }

      std::vector<std::string> numbers;
      for (int i = 0; i < lines.size() - 1; i++) {
        const auto line = std::string_view(lines[i].begin(), lines[i].end());
        auto next_word = line.substr(min_offset, max_offset - min_offset);
        numbers.push_back(std::string(next_word));
      }

      all_numbers.push_back(std::move(numbers));
      min_offset = max_offset + 1;
    }

    std::vector<std::vector<std::string>> all_transposed;
    for (const auto& numbers : all_numbers) {
      std::vector<std::string> transposed;
      for (int offset = 0; offset < numbers.back().size(); offset++) {
        std::string transposing;
        for (const auto& number : numbers) {
          if (number[offset] != ' ') {
            transposing += number[offset];
          }
        }
        transposed.push_back(transposing);
      }
      all_transposed.push_back(transposed);
    }

    std::vector<std::vector<std::string>> all_numbers_old;
    for (int i = 0; i < lines.size(); i++) {
      std::vector<std::string> numbers;
      auto line = std::string_view(lines[i].begin(), lines[i].end());
      std::string::size_type offset = line.find_first_not_of(' ');
      while (true) {
        auto next_space_pos = line.find(' ', offset);
        if (next_space_pos == std::string::npos) {
          if (offset != std::string::npos) {
            auto final_word = line.substr(offset);
            numbers.push_back(std::string(final_word));
          }
          break;
        }
        auto next_word = line.substr(offset, next_space_pos - offset);
        numbers.push_back(std::string(next_word));
        offset = next_space_pos;
        auto next_word_pos = line.find_first_not_of(' ', offset);
        offset = next_word_pos;
      }
      all_numbers_old.push_back(std::move(numbers));
    }

    uint64_t all_total = 0;
    for (int t = 0; t < all_transposed.size(); t++) {
      const auto& transposed = all_transposed[t];
      uint64_t total = all_numbers_old.back()[t] == "*" ? 1 : 0;
      for (int n = 0; n < transposed.size(); n++) {
        if (all_numbers_old.back()[t] == "*") {
          total *= std::stoul(transposed[n]);
        } else {
          total += std::stoul(transposed[n]);
        }
      }
      all_total += total;
    }
    std::println("part 1: {}", all_total);
  }
}

// go through a single column, find last space after all of them, find max of
// these values
