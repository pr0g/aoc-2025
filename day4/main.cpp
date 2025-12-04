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

  const std::vector<std::pair<int, int>> directions = {
    {0, -1}, {-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}};

  {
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
      }
    }
    std::println("part 1: {}", accessiblePositions);
  }

  {
    int rollsRemoved = 0;
    while (true) {
      std::vector<std::pair<int, int>> positionsToRemove;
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
            positionsToRemove.push_back(std::pair{r, c});
          }
        }
      }
      if (positionsToRemove.empty()) {
        break;
      } else {
        rollsRemoved += positionsToRemove.size();
        for (const auto position : positionsToRemove) {
          lines[position.first][position.second] = '.';
        }
      }
    }
    std::println("part 2: {}", rollsRemoved);
  }
}
