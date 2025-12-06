#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day7/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  int splits = 0;
  std::unordered_set<int> beams;
  beams.insert(lines.front().find('S'));
  for (int i = 0; i < lines.size() - 1; i++) {
    auto next_level = i + 1;
    std::unordered_set<int> next_beams;
    for (auto beam_it = beams.begin(); beam_it != beams.end();) {
      auto next_cell = lines[next_level][*beam_it];
      if (next_cell == '^') {
        splits++;
        int beam_position = *beam_it;
        beam_it = beams.erase(beam_it);
        next_beams.insert(beam_position - 1);
        next_beams.insert(beam_position + 1);
      } else {
        beam_it++;
      }
    }
    beams.insert(next_beams.begin(), next_beams.end());
  }

  std::println("part 1: {}", splits);
}
