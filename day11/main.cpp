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

template<class T>
void hash_combine(std::size_t& seed, const T& v) {
  std::hash<T> hasher;
  seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
}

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
    device_lookups.insert({device.device, device.outputs});
  }

  {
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

  {
    struct key_t {
      std::string name;
      bool fft;
      bool dac;
    };

    struct key_equals_t {
      bool operator()(const key_t& lhs, const key_t& rhs) const {
        return lhs.name == rhs.name && lhs.fft == rhs.fft && lhs.dac == rhs.dac;
      }
    };

    struct key_hash_t {
      size_t operator()(const key_t& key) const {
        size_t seed = 0;
        hash_combine(seed, key.name);
        hash_combine(seed, key.dac);
        hash_combine(seed, key.fft);
        return seed;
      }
    };

    std::unordered_map<key_t, int64_t, key_hash_t, key_equals_t> cache;
    std::function<int64_t(const key_t&)> fn = [&](const key_t& start) {
      if (start.name == "out" && start.dac && start.fft) {
        return int64_t{1};
      }
      if (auto it = cache.find(start); it != cache.end()) {
        return it->second;
      }
      const auto outputs = device_lookups[start.name];
      int64_t result = 0;
      for (const auto& output : outputs) {
        const key_t next = {
          .name = output,
          .dac = start.dac || output == "dac",
          .fft = start.fft || output == "fft"};
        result += fn(next);
      }
      cache[start] = result;
      return result;
    };

    const auto part2 = fn(key_t{.name = "svr", .fft = false, .dac = false});
    std::println("part 2: {}", part2);
  }
}
