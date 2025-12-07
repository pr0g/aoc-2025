#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

template<class T>
void hash_combine(std::size_t& seed, const T& v) {
  std::hash<T> hasher;
  seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

int split(std::span<std::string> lines, std::unordered_set<int>& beams) {
  if (lines.empty()) {
    return 1;
  }
  int total = 0;
  for (auto beam_it = beams.begin(); beam_it != beams.end();) {
    const int beam_position = *beam_it;
    const auto next_cell = lines.front()[beam_position];
    if (next_cell == '^') {
      beam_it = beams.erase(beam_it);
      beams.insert(beam_position - 1);
      total += split(lines.subspan(1), beams);
      beams.erase(beam_position - 1);
      beams.insert(beam_position + 1);
      total += split(lines.subspan(1), beams);
      beams.erase(beam_position + 1);
    } else {
      total += split(lines.subspan(1), beams);
      beam_it++;
    }
  }
  return total;
}

int split2(
  const std::vector<std::string>& lines,
  int offset,
  std::unordered_set<int>& beams) {
  if (offset == lines.size()) {
    return 1;
  }
  int total = 0;
  for (auto beam_it = beams.begin(); beam_it != beams.end();) {
    const int beam_position = *beam_it;
    const auto next_cell = lines[offset][beam_position];
    if (next_cell == '^') {
      beam_it = beams.erase(beam_it);
      beams.insert(beam_position - 1);
      total += split2(lines, offset + 1, beams);
      beams.erase(beam_position - 1);
      beams.insert(beam_position + 1);
      total += split2(lines, offset + 1, beams);
      beams.erase(beam_position + 1);
    } else {
      total += split2(lines, offset + 1, beams);
      beam_it++;
    }
  }
  return total;
}

struct pair_hash_t {
  size_t operator()(const std::pair<uint64_t, uint64_t>& p) const {
    size_t seed = 0;
    hash_combine(seed, p.first);
    hash_combine(seed, p.second);
    return seed;
  }
};

struct pair_equals_t {
  size_t operator()(
    const std::pair<uint64_t, uint64_t>& lhs,
    const std::pair<uint64_t, uint64_t>& rhs) const {
    return lhs.first == rhs.first && lhs.second == rhs.second;
  }
};

uint64_t split3(
  const std::vector<std::string>& lines,
  uint64_t offset,
  uint64_t beam,
  std::unordered_map<
    std::pair<uint64_t, uint64_t>,
    uint64_t,
    pair_hash_t,
    pair_equals_t>& cache) {
  if (offset == lines.size()) {
    return 1;
  }
  if (auto it = cache.find({offset, beam}); it != cache.end()) {
    return it->second;
  }
  uint64_t total = 0;
  const auto next_cell = lines[offset][beam];
  if (next_cell == '^') {
    total += split3(lines, offset + 1, beam + 1, cache);
    total += split3(lines, offset + 1, beam - 1, cache);
  } else {
    total += split3(lines, offset + 1, beam, cache);
  }
  cache.insert({{offset, beam}, total});
  return total;
}

int main(int argc, char** argv) {
  std::ifstream reader("day7/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  {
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
  {
    // std::unordered_set<int> beams;
    // beams.insert(lines.front().find('S'));
    std::unordered_map<
      std::pair<uint64_t, uint64_t>, uint64_t, pair_hash_t, pair_equals_t>
      cache;
    auto part_2 = split3(lines, 1, lines.front().find('S'), cache);
    std::println("part 1: {}", part_2);
  }
}
