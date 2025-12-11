#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
  std::ifstream reader("day11/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }
  struct device_t {
    std::string device;
    std::vector<std::string> outputs;
  };
  std::vector<device_t> devices;
  for (const auto& line : lines) {
    auto divide_pos = line.find(':');
    auto device = line.substr(0, divide_pos);
    auto remaining = line.substr(divide_pos + 2);

    auto outputs = remaining | std::views::split(' ')
                 | std::views::transform(
                     [](auto&& r) { return std::string(r.begin(), r.end()); })
                 | std::ranges::to<std::vector<std::string>>();
    devices.push_back({.device = device, .outputs = outputs});
  }

  using device_lookups_t =
    std::unordered_map<std::string, std::vector<std::string>>;
  device_lookups_t device_lookups;
  for (const auto& device : devices) {
    // std::println("{}: {}", device.device, device.outputs);
    device_lookups.insert({device.device, device.outputs});
  }

  auto start = device_lookups["you"];

  std::function<int(const std::vector<std::string>& outputs)> fn =
    [&](const std::vector<std::string>& outputs) {
      if (outputs == std::vector<std::string>(1, "out")) {
        return 1;
      }
      int result = 0;
      for (const auto& output : outputs) {
        const auto& next_outputs = device_lookups[output];
        result += fn(next_outputs);
      }
      return result;
    };

  const auto part1 = fn(start);
  std::println("part 1: {}", part1);
}
