#include <algorithm>
#include <cassert>
#include <cstddef>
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
class RainBucket {
public:
  int trapWaterSlow(const std::vector<int> &height) const {
    const auto rows = *std::max_element(height.cbegin(), height.cend());
    auto checkFilled = [&height](size_t r, size_t c) -> bool {
      return height[c] > r;
    };
    int filledBucket = 0;
    for (size_t r = 0; r < rows; ++r) {
      int potentialBucket = 0;
      bool leftBound = false;
      for (size_t c = 0; c < height.size(); ++c) {
        const auto filled = checkFilled(r, c);
        if (!leftBound) {
          if (filled) {
            leftBound = true;
          }
        } else {
          if (filled) {
            filledBucket += potentialBucket;
            potentialBucket = 0;
          } else {
            ++potentialBucket;
          }
        }
      }
    }
    return filledBucket;
  }
  int trapWater(const std::vector<int> &height) const {

    int currentWater = 0;
    for (auto it = height.cbegin(); it != height.cend(); ++it) {

      const auto bucket = std::min(*std::max_element(height.cbegin(), it),
                                   *std::max_element(it, height.cend())) -
                          *it;
      if (bucket > 0) {
        currentWater += bucket;
      }
    }
    return currentWater;
  }

  static void test() {
    simpleTest();
    mediumTest();
  }

private:
  static void simpleTest() {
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

  static void mediumTest() {
    const auto obj = RainBucket();
    std::vector<int> input(15000);
    std::ranges::iota(input, 0);
    const auto output = obj.trapWater(input);
    std::printf("in (0..15000) out %d \n", output);
    assert(output == 0);
  }
};

int main() {
  RainBucket::test();

  std::printf("Completed\n");
}
