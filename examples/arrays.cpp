#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
/*
 Given n non-negative integers representing an elevation map
 where the width of each bar is 1, compute how much water
 it can trap after raining.

Example 1:
Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6
Explanation: The above elevation map (black section) is
represented by array [0,1,0,2,1,0,1,3,2,1,2,1]. In this
case, 6 units of rain water (blue section) are being trapped.

Example 2:
Input: height = [4,2,0,3,2,5]
Output: 9

Constraints:
n == height.length
1 <= n <= 2 * 10^4
0 <= height[i] <= 10^5
 */
struct RainBucket {
  int trapWater(const std::vector<int> &height) const { return -1; }
};

int main() {
  const auto obj = RainBucket();
  const std::vector<std::pair<std::vector<int>, int>> inputsOutputs = {
      std::make_pair<std::vector<int>, int>(
          {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6),
      std::make_pair<std::vector<int>, int>({4, 2, 0, 3, 2, 5}, 9),
  };

  std::for_each(inputsOutputs.cbegin(), inputsOutputs.cend(),
                [&obj](const auto &inOutPair) {
                  assert(obj.trapWater(inOutPair.first) == inOutPair.second);
                });
}
