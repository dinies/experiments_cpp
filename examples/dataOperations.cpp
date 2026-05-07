#include <cassert>
#include <cstdio>
#include <list>
#include <vector>

/** Range Module
A Range Module is a module that tracks ranges of numbers.
Design a data structure to track the ranges represented
as half-open intervals and query about them.

A half-open interval [left, right) denotes all the real
numbers x where left <= x < right.

Implement the RangeModule class:

RangeModule() Initializes the object of the data structure.

void addRange(int left, int right)
Adds the half-open interval [left, right), tracking every
real number in that interval. Adding an interval that
partially overlaps with currently tracked numbers should
add any numbers in the interval [left, right)
that are not already tracked.

boolean queryRange(int left, int right)
Returns true if every real number in the interval [left,
right) is currently being tracked, and false otherwise.

void removeRange(int left, int right)
Stops tracking every real number currently being
tracked in the half-open interval [left, right).

Example 1:
Input
["RangeModule", "addRange", "removeRange",
"queryRange", "queryRange", "queryRange"]
[[], [10, 20], [14, 16],
[10, 14], [13, 15], [16, 17]]
Output
[null, null, null, true, false, true]

Explanation
RangeModule rangeModule = new RangeModule();
rangeModule.addRange(10, 20);
rangeModule.removeRange(14, 16);
rangeModule.queryRange(10, 14);
// return True,(Every number in [10, 14) is being tracked)
rangeModule.queryRange(13, 15);
// return False,(Numbers like 14, 14.03, 14.17
// in [13, 15) are not being tracked)
rangeModule.queryRange(16, 17);
// return True, (The number 16 in [16, 17) is
// still being tracked, despite the remove operation)


Your RangeModule object will be instantiated and called as such:
RangeModule* obj = new RangeModule();
obj->addRange(left,right);
bool param_2 = obj->queryRange(left,right);
obj->removeRange(left,right);

Constraints:
1 <= left < right <= 10^9
At most 10^4 calls will be made to addRange,
queryRange, and removeRange.
 */

namespace numbers_ranges {
class RangeModule {
public:
  RangeModule() {}

  /*  2, 3, 5, 8, 9, 10
   * { 2 , 4}
   * { 5 , 6}
   * { 8 , 11}
   * >>> nl   nr     l1    r1   l1  r1 l2    r2
   * 1) _________------_____ = __----___------_____
   *     {----}
   *     no overlap: we can assume that nl < nr and l_i < r_i
   *     nr < l1 || r1 < nl
   *
   * 2) _________------_____ = ______---------_____
   *         {----}
   *     partial overlap before -> extend existing
   *
   * 3) _________------_____ = ______-----------___
   *         {-----------}
   *     complete outer overlap -> extend existing
   *
   * 4) _________------_____ = _________------_____
   *             {---}
   *     complete inner overlap -> no changes
   *
   * 5) _________------_____ = _________----------_
   *              {------}
   *     partial overlap after -> extend existing
   *
   * 6) ___----__---________ = ___---------________
   *        {----}
   *    double partial overlap -> merge two existing
   *
   * 7) ___----__---___--___ = ___--------------___
   *        {-----------}
   *    multiple overlap -> merge overlapping
   */
  void addRange(int left, int right) {
    assert(left < right);
    const std::pair<int, int> inputRange = {left, right};
    bool hasBeenAdded = false;
    for (auto it = ranges.begin(); it != ranges.end(); ++it) {
      auto &currRange = *it;
      auto mergeContiguous = [this](auto &currIt) {
        auto nextIt = currIt;
        std::advance(nextIt, 1);
        if (nextIt != ranges.end()) {
          if (currIt->second == nextIt->first) {
            currIt->second = nextIt->second;
            ranges.erase(nextIt);
          }
        }
      };
      if (overlap(currRange, inputRange)) {
        currRange = sum(currRange, inputRange);
        hasBeenAdded = true;
        mergeContiguous(it);
        continue;
      }
      if (currRange.first > inputRange.second && !hasBeenAdded) {
        ranges.insert(it, inputRange);
        hasBeenAdded = true;
        mergeContiguous(it);
        break;
      }
    }
    if (!hasBeenAdded) {
      ranges.push_back(inputRange);
    }
  }

  bool queryRange(int left, int right) {
    assert(left < right);
    const std::pair<int, int> inputRange = {left, right};
    for (auto it = ranges.begin(); it != ranges.end(); ++it) {
      auto &currRange = *it;
      if (overlap(currRange, inputRange)) {
        const auto subtraction = subtract(inputRange, currRange);
        return subtraction.empty();
      }
    }
    return false;
  }

  void removeRange(int left, int right) {
    assert(left < right);
    const std::pair<int, int> inputRange = {left, right};
    for (auto it = ranges.begin(); it != ranges.end(); ++it) {
      auto &currRange = *it;
      if (overlap(currRange, inputRange)) {
        const auto subtraction = subtract(currRange, inputRange);
        it = ranges.erase(it);
        for (const auto &res : subtraction) {
          ranges.insert(it, res);
        }
        continue;
      }
      if (currRange.second > inputRange.first) {
        return;
      }
    }
  }

  static void test() {
    simpleTest();
    mediumTest();
    hardTest();
  }

private:
  std::list<std::pair<int, int>> ranges = {};

  // [5 , 6), [6, 8)
  // a.f a.s  b.f b.s
  bool overlap(const std::pair<int, int> &a, const std::pair<int, int> &b) {
    return !(a.second <= b.first || b.second <= a.first);
  }

  std::pair<int, int> sum(const std::pair<int, int> &a,
                          const std::pair<int, int> &b) {
    return {std::min(a.first, b.first), std::max(a.second, b.second)};
  }

  std::vector<std::pair<int, int>> subtract(const std::pair<int, int> &a,
                                            const std::pair<int, int> &b) {
    if (b.first <= a.first && a.second <= b.second) {
      return {};
    }
    if (a.first < b.first && b.second < a.second) {
      return {{a.first, b.first}, {b.second, a.second}};
    }
    if (a.first < b.first) {
      return {{a.first, b.first}};

    } else {
      return {{b.second, a.second}};
    }
  }
  static void simpleTest() {
    RangeModule *obj = new RangeModule();
    obj->addRange(10, 20);
    obj->removeRange(14, 16);
    assert(obj->queryRange(10, 14) == true);
    assert(obj->queryRange(13, 15) == false);
    assert(obj->queryRange(16, 17) == true);
  }
  static void mediumTest() {
    RangeModule *obj = new RangeModule();
    obj->addRange(5, 8);
    assert(obj->queryRange(3, 4) == false);
    obj->removeRange(5, 6);
    obj->removeRange(3, 6);
    obj->addRange(1, 3);
    assert(obj->queryRange(2, 3) == true);
    obj->addRange(4, 8);
    assert(obj->queryRange(2, 3) == true);
    obj->removeRange(4, 9);
  }
  static void hardTest() {
    RangeModule *obj = new RangeModule();
    obj->addRange(6, 8);
    obj->removeRange(7, 8);
    obj->removeRange(8, 9);
    obj->addRange(8, 9);
    obj->removeRange(1, 3);
    obj->addRange(1, 8);
    assert(obj->queryRange(2, 4) == true);
    assert(obj->queryRange(2, 9) == true);
    assert(obj->queryRange(4, 6) == true);
  }
};

} // namespace numbers_ranges

int main() {
  numbers_ranges::RangeModule::test();

  std::printf("Completed\n");
}
