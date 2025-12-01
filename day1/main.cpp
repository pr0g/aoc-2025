#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day1/input.txt");
  std::vector<std::string> rotation_values;
  for (std::string line; std::getline(reader, line);) {
    rotation_values.push_back(line);
  }
  enum class direction_e { left, right };
  struct rotation_t {
    direction_e direction;
    int distance;
  };
  std::vector<rotation_t> rotations;
  std::transform(
    rotation_values.begin(), rotation_values.end(),
    std::back_inserter(rotations), [](const std::string& rotation_str) {
      auto direction =
        rotation_str[0] == 'L' ? direction_e::left : direction_e::right;
      auto distance = std::stoi(rotation_str.substr(1));
      return rotation_t{.direction = direction, .distance = distance};
    });
  int pointing = 50;
  const int zeros = std::accumulate(
    rotations.begin(), rotations.end(), 0,
    [&pointing](int acc, const rotation_t& rotation) {
      pointing += 100;
      if (rotation.direction == direction_e::left) {
        pointing -= rotation.distance;
      } else if (rotation.direction == direction_e::right) {
        pointing += rotation.distance;
      }
      pointing %= 100;
      if (pointing == 0) {
        acc += 1;
      }
      return acc;
    });
  std::println("part 1: {}", zeros);
}
