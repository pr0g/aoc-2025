#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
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

int64_t joltage_requirements_internal(
  const std::vector<std::vector<int64_t>>& numbers,
  int64_t offset,
  std::vector<int64_t> target,
  std::map<std::pair<int64_t, std::string>, int64_t>& cache) {
  if (std::all_of(
        target.begin(), target.end(), [](int64_t v) { return v == 0; })) {
    return 0;
  } else if (
    numbers.empty() || std::any_of(target.begin(), target.end(), [](int64_t v) {
      return v < 0;
    })) {
    return -1;
  }
  auto target_range = target | std::views::transform([](auto num) {
                        return std::to_string(num);
                      });
  auto target_str = std::string();
  for (const auto& str : target_range) {
    target_str += str;
  }
  if (auto it = cache.find({offset, target_str}); it != cache.end()) {
    return it->second;
  }
  auto head = numbers.front();
  auto tail =
    std::vector<std::vector<int64_t>>(numbers.begin() + 1, numbers.end());
  auto next = target;
  for (int i = 0; i < head.size(); i++) {
    next[head[i]] -= 1;
  }
  auto including = joltage_requirements_internal(numbers, offset, next, cache);
  auto excluding =
    joltage_requirements_internal(tail, offset + 1, target, cache);
  if (including == -1 && excluding == -1) {
    cache.insert({{offset, target_str}, -1});
    return -1;
  } else if (including == -1) {
    cache.insert({{offset, target_str}, excluding});
    return excluding;
  } else if (excluding == -1) {
    cache.insert({{offset, target_str}, 1 + including});
    return 1 + including;
  } else {
    cache.insert(
      {{offset, target_str}, std::min<int>(1 + including, excluding)});
    return std::min(1 + including, excluding);
  }
}

int64_t joltage_requirements(
  const std::vector<std::vector<int64_t>>& buttons,
  const std::vector<int64_t>& joltage) {
  std::map<std::pair<int64_t, std::string>, int64_t> cache;
  return joltage_requirements_internal(buttons, 0, joltage, cache);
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
    std::vector<int64_t> target_joltages;
    std::vector<int64_t> joltages;
  };

  std::vector<machine_t> machines;
  for (const auto& line : lines) {
    auto state_start = line.find_first_of('[');
    auto state_end = line.find_first_of(']');
    auto target_state_str = line.substr(state_start + 1, state_end - 1);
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

    auto joltage_start = line.find_first_of('{');
    auto joltage_end = line.find_last_of('}');
    auto joltage_str =
      line.substr(joltage_start + 1, joltage_end - joltage_start - 1);

    auto target_joltages = joltage_str | std::views::split(',')
                         | std::views::transform([](const auto&& number) {
                             std::string_view sv(number.begin(), number.end());
                             return std::stoul(std::string(sv));
                           })
                         | std::ranges::to<std::vector<int64_t>>();

    machine.joltages.resize(target_joltages.size());
    machine.target_joltages = std::move(target_joltages);

    machines.push_back(machine);
  }

  {
    int part_1 = 0;
    for (auto& machine : machines) {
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

  // slow
  {
    // auto part_2 = int64_t{0};
    // for (const auto& machine : machines) {
    //   auto joltage_requirement =
    //     joltage_requirements(machine.button_lists, machine.target_joltages);
    //   part_2 += joltage_requirement;
    // }
    // std::println("part 2: {}", part_2);
  }

  int64_t part_2 = 0;
  for (auto& machine : machines) {
    std::unordered_map<int, std::vector<std::vector<button_list_t>>>
      button_groups;
    std::function<std::vector<std::vector<button_list_t>>(
      std::span<const button_list_t>, int offset)>
      find_all_button_combinations =
        [&](std::span<const button_list_t> button_lists, int offset = 0) {
          if (offset == button_lists.size()) {
            return std::vector<std::vector<button_list_t>>{{}};
          }
          if (auto it = button_groups.find(offset); it != button_groups.end()) {
            return it->second;
          }
          std::vector<std::vector<button_list_t>> result;
          auto head = button_lists[offset];
          for (auto& including :
               find_all_button_combinations(button_lists, offset + 1)) {
            including.insert(including.begin(), head);
            result.push_back(including);
          }
          const auto excluding =
            find_all_button_combinations(button_lists, offset + 1);
          result.insert(result.end(), excluding.begin(), excluding.end());
          button_groups.insert({offset, result});
          return result;
        };

    std::unordered_map<std::string, std::optional<int64_t>> cache_presses;
    std::function<std::optional<int64_t>(
      const std::vector<std::vector<button_list_t>>&, std::span<int64_t>)>
      presses =
        [&](
          const std::vector<std::vector<button_list_t>>& all_button_presses,
          std::span<int64_t> target_joltages) {
          if (std::all_of(
                target_joltages.begin(), target_joltages.end(),
                [](const int64_t joltage) { return joltage == 0; })) {
            return std::make_optional(int64_t{0});
          }
          const auto key = target_joltages
                         | std::views::transform([](const int64_t joltage) {
                             return std::to_string(joltage);
                           })
                         | std::views::join | std::ranges::to<std::string>();
          if (auto it = cache_presses.find(key); it != cache_presses.end()) {
            return it->second;
          }
          std::optional<int64_t> result;
          for (const auto& buttons_group : all_button_presses) {
            std::vector<int64_t> next_target_joltages = std::vector<int64_t>{
              target_joltages.begin(), target_joltages.end()};
            for (auto buttons : buttons_group) {
              for (const auto button : buttons) {
                next_target_joltages[button] -= 1;
              }
            }
            // check valid conditions before halving
            const bool has_negative = std::any_of(
              next_target_joltages.begin(), next_target_joltages.end(),
              [](const int64_t joltage) { return joltage < 0; });
            const bool has_odd = std::any_of(
              next_target_joltages.begin(), next_target_joltages.end(),
              [](const int64_t joltage) { return (joltage & 1) == 1; });
            if (has_negative || has_odd) {
              continue;
            }
            for (auto& t : next_target_joltages) {
              t /= int64_t{2};
            }
            if (auto temp = presses(all_button_presses, next_target_joltages);
                temp.has_value()) {
              auto total = int64_t{
                int64_t{2} * (*temp)
                + static_cast<int64_t>(buttons_group.size())};
              result = std::min<int64_t>(
                total, result.value_or(std::numeric_limits<int64_t>::max()));
            }
          }
          cache_presses.insert({key, result});
          return result;
        };

    auto before_combinations = std::chrono::steady_clock::now();
    const auto all_button_presses =
      find_all_button_combinations(machine.button_lists, 0);
    // std::println(
    //   "combinations duration: {}",
    //   std::chrono::duration<double>(
    //     std::chrono::steady_clock::now() - before_combinations)
    //     .count());

    auto before_presses = std::chrono::steady_clock::now();
    if (const auto result =
          presses(all_button_presses, machine.target_joltages);
        result.has_value()) {
      part_2 += *result;
    }
    // std::println(
    //   "presses duration: {}",
    //   std::chrono::duration<double>(
    //     std::chrono::steady_clock::now() - before_presses)
    //     .count());
  }
  std::println("part 2: {}", part_2);
}
