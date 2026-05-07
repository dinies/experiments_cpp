#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <limits>
#include <numeric>
#include <stack>
#include <vector>

namespace adsCampaign {

int planCampaign(const std::vector<int> &costs, int numWeeks) {
  if (costs.empty() && numWeeks == 0) {
    return 0;
  }
  assert(costs.size() >= numWeeks);
  assert(numWeeks > 0);
  int solutionCost = std::numeric_limits<int>::max();
  using stackElement = std::pair<std::vector<int>, std::vector<int>>;
  std::stack<stackElement> stack;
  stack.push({{}, costs});

  while (!stack.empty()) {
    const auto curr = stack.top();
    stack.pop();
    const auto &planned = curr.first;
    const auto &leftover = curr.second;

    const int currCost = std::accumulate(planned.cbegin(), planned.cend(), 0);
    if (currCost > solutionCost) {
      continue;
    }
    if (planned.size() == numWeeks) {
      assert(leftover.empty());
      if (currCost < solutionCost) {
        solutionCost = currCost;
      }
      continue;
    }
    const int toAllocFromLeftovers = numWeeks - planned.size();
    assert(toAllocFromLeftovers > 0);
    assert(!leftover.empty());
    if (toAllocFromLeftovers == 1) {
      std::vector<int> newPlanned = planned;
      newPlanned.push_back(
          *std::max_element(leftover.cbegin(), leftover.cend()));
      stack.push({newPlanned, {}});
      continue;
    }
    for (int i = 0; i < leftover.size() - toAllocFromLeftovers + 1; ++i) {
      std::vector<int> newPlanned = planned;
      newPlanned.push_back(
          *std::max_element(leftover.cbegin(), leftover.cbegin() + i + 1));
      std::vector<int> newLeftOver(leftover.cbegin() + i + 1, leftover.cend());
      stack.push({newPlanned, newLeftOver});
    }
  }

  return solutionCost;
}

int planCampaign2(const std::vector<int> &costs, int numWeeks) {
  if (costs.empty() || numWeeks == 0) {
    return 0;
  }
  int result = std::numeric_limits<int>::max();
  std::stack<std::pair<std::vector<int>, std::vector<int>>> stack;
  stack.push({{}, costs});

  while (!stack.empty()) {
    const auto curr = stack.top();
    stack.pop();
    const auto &assigned = curr.first;
    const auto &leftover = curr.second;

    const int weeksToPlan = numWeeks - assigned.size();

    const int cost = std::accumulate(assigned.cbegin(), assigned.cend(), 0);
    if (cost >= result) {
      continue;
    }
    if (weeksToPlan == 0) {
      result = std::min(cost, result);
      continue;
    }
    if (weeksToPlan == 1) {
      assert(!leftover.empty());
      auto newAssigned = assigned;
      newAssigned.push_back(
          *std::max_element(leftover.cbegin(), leftover.cend()));
      stack.push({newAssigned, {}});
      continue;
    }

    for (int idx = 0; idx <= leftover.size() - weeksToPlan; ++idx) {
      auto newAssigned = assigned;
      newAssigned.push_back(
          *std::max_element(leftover.cbegin(), leftover.begin() + idx + 1));
      auto newLeftOver =
          std::vector(leftover.cbegin() + idx + 1, leftover.cend());
      stack.push({newAssigned, newLeftOver});
    }
  }
  return result;
}

void test() {
  const std::vector<std::tuple<std::vector<int>, int, int>> insOuts = {
      {{1, 6}, 1, 6},
      {{10, 1, 10, 2}, 3, 21},
      {{10, 1, 10, 2}, 2, 12},
      {{10, 1, 10, 2}, 4, 23},
      {{10, 1, 10, 2}, 1, 10},
      {{1, 2, 3, 4}, 4, 10},
      {{1, 2, 3, 4}, 3, 7},
      {{1, 2, 3, 4}, 2, 5},
      {{1, 2, 3, 4}, 1, 4},
      {{1, 2, 3, 2, 1, 2, 3, 4}, 8, 18},
      {{1, 2, 3, 2, 1, 2, 3, 4}, 7, 15},
  };
  std::ranges::for_each(insOuts, [](const auto inOut) {
    assert(planCampaign(std::get<0>(inOut), std::get<1>(inOut)) ==
           std::get<2>(inOut));
  });
  size_t counter = 0;
  std::ranges::for_each(insOuts, [&counter](const auto inOut) {
    assert(planCampaign2(std::get<0>(inOut), std::get<1>(inOut)) ==
           std::get<2>(inOut));
  });
}
} // namespace adsCampaign

int main() {
  adsCampaign::test();
  std::printf("Completed\n");
  return 0;
}
