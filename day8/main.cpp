#include <algorithm>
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

using junction_box_t = std::vector<int64_t>;

float junction_box_distance(
  const junction_box_t& lhs, const junction_box_t& rhs) {
  int64_t x = lhs[0] - rhs[0];
  int64_t y = lhs[1] - rhs[1];
  int64_t z = lhs[2] - rhs[2];
  return std::sqrt(float(x * x + y * y + z * z));
}

int main(int argc, char** argv) {
  std::ifstream reader("day8/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }

  std::vector<junction_box_t> junction_boxes;
  for (const auto line : lines) {
    auto digits = line | std::views::split(',')
                | std::views::transform([](const auto&& rng) {
                    std::string_view sv(rng.begin(), rng.end());
                    return std::stoul(std::string(sv));
                  })
                | std::ranges::to<std::vector<int64_t>>();
    junction_boxes.push_back(digits);
  }

  // std::vector<std::vector<junction_box_t>> circuits;
  std::vector<std::set<int64_t>> circuits;
  std::set<std::pair<int64_t, int64_t>> connected;

  while (true) {
    // for (int c = 0; c < 1000; c++) {
    std::pair<int64_t, int64_t> closest;
    float min_distance = std::numeric_limits<float>::max();
    for (int i = 0; i < junction_boxes.size(); i++) {
      for (int j = i + 1; j < junction_boxes.size(); j++) {
        if (connected.find({i, j}) != connected.end()) {
          continue;
        }
        auto distance =
          junction_box_distance(junction_boxes[i], junction_boxes[j]);
        if (distance < min_distance) {
          min_distance = distance;
          closest = std::pair{i, j};
        }
      }
    }
    // if (min_distance == std::numeric_limits<float>::max()) {
    //   break;
    // }
    connected.insert(closest);

    // bool merged = false;
    // for (auto& circuit : circuits) {
    int matched_first = -1;
    for (int c = 0; c < circuits.size(); c++) {
      auto circuit = circuits[c];
      if (circuit.contains(closest.first)) {
        matched_first = c;
        break;
      }
    }

    int matched_second = -1;
    for (int c = 0; c < circuits.size(); c++) {
      auto circuit = circuits[c];
      if (circuit.contains(closest.second)) {
        matched_second = c;
        break;
      }
    }

    bool merged = false;
    if (
      matched_first != -1 && matched_second != -1
      && matched_first != matched_second) {
      circuits[matched_first].insert(
        circuits[matched_second].begin(), circuits[matched_second].end());
      circuits.erase(circuits.begin() + matched_second);
      merged = true;
    } else if (matched_first != -1) {
      circuits[matched_first].insert(closest.first);
      circuits[matched_first].insert(closest.second);
      merged = true;
    } else if (matched_second != -1) {
      circuits[matched_second].insert(closest.first);
      circuits[matched_second].insert(closest.second);
      merged = true;
    }

    if (!merged) {
      std::set<int64_t> circuit;
      circuit.insert(closest.first);
      circuit.insert(closest.second);
      circuits.push_back(std::move(circuit));
    }

    for (int c = 0; c < circuits.size(); c++) {
      auto circuit = circuits[c];
      if (circuit.size() == junction_boxes.size()) {
        auto lhs = junction_boxes[closest.first][0];
        auto rhs = junction_boxes[closest.second][0];
        std::println("{}", rhs * lhs);
        goto end;
      }
    }

    int test;
    test = 0;
  }

end:

  int i;
  i = 0;

  std::sort(
    circuits.begin(), circuits.end(),
    [](const auto& lhs, const auto& rhs) { return lhs.size() > rhs.size(); });

  std::println(
    "part 1: {}", circuits[0].size() * circuits[1].size() * circuits[2].size());
}
