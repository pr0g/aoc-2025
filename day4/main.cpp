#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day4/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }

  std::vector<std::pair<int, int>> directions = {
    {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}};

  int accessiblePositions = 0;
  for (int r = 0; r < lines.size(); r++) {
    for (int c = 0; c < lines.back().size(); c++) {
      auto current = lines[r][c];
      if (current != '@') {
        continue;
      }
      int paperRollCount = 0;
      for (const auto& direction : directions) {
        auto next = std::pair{r + direction.first, c + direction.second};
        if (
          next.first < 0 || next.first >= lines.size() || next.second < 0
          || next.second >= lines.back().size()) {
          continue;
        }
        if (lines[next.first][next.second] == '@') {
          paperRollCount++;
        }
      }
      if (paperRollCount < 4) {
        accessiblePositions++;
      }
      // std::printf("%c", lines[r][c]);
    }
    // std::println("");
  }
  std::println("part 1: {}", accessiblePositions);
}
