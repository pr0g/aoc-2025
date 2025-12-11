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

template<typename Range>
auto head_tail(Range&& r) {
  std::span s{r};
  return std::pair<decltype(s.front()), decltype(s.subspan(1))>(
    s.front(), s.subspan(1));
}

int main(int argc, char** argv) {
  std::ifstream reader("day10/input.txt");
  std::vector<std::string> lines;
  for (std::string line; std::getline(reader, line);) {
    lines.push_back(line);
  }

  using button_list_t = std::vector<int64_t>;

  struct machine_t {
    std::vector<bool> target_state;
    std::vector<bool> state;
    std::vector<button_list_t> button_lists;
  };

  std::vector<machine_t> machines;
  for (const auto& line : lines) {
    auto state_start = line.find_first_of('[');
    auto state_end = line.find_first_of(']');
    auto target_state_str = line.substr(state_start + 1, state_end - 1);
    // std::println("{}", target_state_str);
    machine_t machine;
    for (const auto c : target_state_str) {
      machine.target_state.push_back(
        c == '.'   ? false
        : c == '#' ? true
                   : false);
    }
    machine.state.resize(machine.target_state.size(), false);

    auto button_start = line.find_first_of('(');
    auto button_end = line.find_last_of(')');
    auto buttons_str = line.substr(button_start, button_end - button_start + 1);

    auto button_lists = buttons_str | std::views::split(' ')
                      | std::views::transform([](auto&& r) {
                          return std::string(r.begin(), r.end());
                        })
                      | std::ranges::to<std::vector<std::string>>();

    for (const auto button_list_str : button_lists) {
      auto button_list_substr =
        button_list_str.substr(1, button_list_str.size() - 2);
      auto button_list = button_list_substr | std::views::split(',')
                       | std::views::transform([](const auto&& number) {
                           std::string_view sv(number.begin(), number.end());
                           return std::stoul(std::string(sv));
                         })
                       | std::ranges::to<std::vector<int64_t>>();
      machine.button_lists.push_back(button_list);
    }
    machines.push_back(machine);
  }

  int part_1 = 0;
  for (auto& machine : machines) {
    // std::println("{}", machine.state);
    // std::println("{}", machine.target_state);
    // std::println("{}", machine.button_lists);

    std::function<int(std::span<button_list_t>, std::vector<bool>, int)> fn =
      [&](
        std::span<button_list_t> button_lists, std::vector<bool> state,
        int presses) {
        if (state == machine.target_state) {
          return presses;
        } else if (button_lists.empty()) {
          return std::numeric_limits<int>::max();
        }

        auto [head, tail] = head_tail(button_lists);

        std::vector<bool> next_state = state;
        for (auto button_index : head) {
          next_state[button_index] = !next_state[button_index];
        }

        const auto including = fn(tail, next_state, presses + 1);
        const auto excluding = fn(tail, state, presses);

        return std::min(excluding, including);
      };

    auto r = fn(machine.button_lists, machine.state, 0);

    part_1 += r;
  }

  std::println("part 1: {}", part_1);
}
