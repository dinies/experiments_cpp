
/** Simple Bank System
You have been tasked with writing a program for a popular
bank that will automate all its incoming transactions
(transfer, deposit, and withdraw).
The bank has n accounts numbered from 1 to n.
The initial balance of each account is stored in a
0-indexed integer array balance,
with the (i + 1)th account having
an initial balance of balance[i].

Execute all the valid transactions.
A transaction is valid if:

The given account number(s) are between 1 and n,
and The amount of money withdrawn or transferred
from is less than or equal to the balance of the account.

Implement the Bank class:

Bank(long[] balance)
Initializes the object with
the 0-indexed integer array balance.

boolean transfer(int account1, int account2, long money)
Transfers money dollars from the account numbered
account1 to the account numbered account2.
Return true if the transaction was successful,
false otherwise.

boolean deposit(int account, long money)
Deposit money dollars into the account numbered account.
Return true if the transaction was successful,
false otherwise.

boolean withdraw(int account, long money)
Withdraw money dollars from the account numbered account.
Return true if the transaction was successful,
false otherwise.

Example 1:
Input
["Bank", "withdraw", "transfer", "deposit", "transfer", "withdraw"]
[[[10, 100, 20, 50, 30]], [3, 10], [5, 1, 20], [5, 20], [3, 4, 15], [10, 50]]

Output
[null, true, true, true, false, false]

Explanation
Bank bank = new Bank([10, 100, 20, 50, 30]);
bank.withdraw(3, 10);
// return true, account 3 has a balance of $20,
// so it is valid to withdraw $10.
// Account 3 has $20 - $10 = $10.

bank.transfer(5, 1, 20);
// return true, account 5 has a balance of $30,
// so it is valid to transfer $20.
// Account 5 has $30 - $20 = $10,
// and account 1 has $10 + $20 = $30.

bank.deposit(5, 20);
// return true, it is valid to deposit $20 to account 5.
// Account 5 has $10 + $20 = $30.

bank.transfer(3, 4, 15);
// return false, the current balance of account 3 is $10,
// so it is invalid to transfer $15 from it.

bank.withdraw(10, 50);
// return false, it is invalid because account 10 does not exist.

Your Bank object will be instantiated and called as such:
Bank* obj = new Bank(balance);
bool param_1 = obj->transfer(account1,account2,money);
bool param_2 = obj->deposit(account,money);
bool param_3 = obj->withdraw(account,money);

Constraints:
n == balance.length
1 <= n, account, account1, account2 <= 10^5
0 <= balance[i], money <= 10^12
At most 10^4 calls will be made to each function
transfer, deposit, withdraw.
 */

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <map>
#include <ranges>
#include <vector>
namespace bank {
class Bank {
public:
  Bank(std::vector<long long> &balance) : accountsBalance(balance) {};

  bool transfer(int account1, int account2, long long money) {
    if (!areAccNumValid({account1, account2})) {
      return false;
    }
    auto &outBalance = accountsBalance[account1 - 1];
    auto &inBalance = accountsBalance[account2 - 1];
    if (outBalance < money) {
      return false;
    }
    outBalance -= money;
    inBalance += money;
    return true;
  };

  bool deposit(int account, long long money) {
    if (!areAccNumValid({account})) {
      return false;
    }
    accountsBalance[account - 1] += money;
    return true;
  };

  bool withdraw(int account, long long money) {
    if (!areAccNumValid({account})) {
      return false;
    }
    auto &balance = accountsBalance[account - 1];
    if (balance < money) {
      return false;
    }
    balance -= money;
    return true;
  };

  static void test() {
    std::vector<long long> balance = {10, 100, 20, 50, 30};
    Bank *obj = new Bank(balance);

    assert(obj->withdraw(3, 10) == true);
    assert(obj->transfer(5, 1, 20) == true);
    assert(obj->deposit(5, 20) == true);
    assert(obj->transfer(3, 4, 15) == false);
    assert(obj->withdraw(10, 50) == false);
  }

private:
  std::vector<long long> accountsBalance;

  bool areAccNumValid(std::vector<int> nums) {
    return std::ranges::none_of(
        nums, [this](int n) { return n > accountsBalance.size() + 1; });
  }
};
} // namespace bank

/** Design Twitter

Design a simplified version of Twitter where users can post tweets,
follow/unfollow another user, and is able to see the 10 most recent
tweets in the user's news feed.

Implement the Twitter class:

Twitter() Initializes your twitter object.

void postTweet(int userId, int tweetId)
Composes a new tweet with ID tweetId by the user userId.
Each call to this function will be made with a unique tweetId.

List<Integer> getNewsFeed(int userId)
Retrieves the 10 most recent tweet IDs in the user's news feed.
Each item in the news feed must be posted by users who the user
followed or by the user themself. Tweets must be ordered from
most recent to least recent.

void follow(int followerId, int followeeId)
The user with ID followerId started following the user with
ID followeeId.

void unfollow(int followerId, int followeeId)
The user with ID followerId started unfollowing the user
with ID followeeId.

Example 1:
Input
["Twitter", "postTweet", "getNewsFeed", "follow", "postTweet", "getNewsFeed",
"unfollow", "getNewsFeed"]
[[], [1, 5], [1], [1, 2], [2, 6], [1], [1, 2], [1]]
Output
[null, null, [5], null, null, [6, 5], null, [5]]

Explanation
Twitter twitter = new Twitter();
twitter.postTweet(1, 5);
// User 1 posts a new tweet (id = 5).
twitter.getNewsFeed(1);
// User 1's news feed should return a list with 1 tweet
id -> [5]. return [5] twitter.follow(1, 2);
// User 1 follows user 2.
twitter.postTweet(2, 6);
// User 2 posts a new tweet (id = 6).
twitter.getNewsFeed(1);
// User 1's news feed should return a list with 2 tweet ids -> [6, 5].
// Tweet id 6 should precede tweet id 5 because it is posted after
tweet id 5.
twitter.unfollow(1, 2);
// User 1 unfollows user 2.
twitter.getNewsFeed(1);
// User 1's news feed should return a list with 1 tweet
id -> [5], since user 1 is no longer following user 2.

Your Twitter object will be instantiated and called as such:
Twitter* obj = new Twitter();
obj->postTweet(userId,tweetId);
vector<int> param_2 = obj->getNewsFeed(userId);
obj->follow(followerId,followeeId);
obj->unfollow(followerId,followeeId)

Constraints:
1 <= userId, followerId, followeeId <= 500
0 <= tweetId <= 10^4
All the tweets have unique IDs.
At most 3 * 10^4 calls will be made to postTweet,
getNewsFeed, follow, and unfollow.
A user cannot follow himself.
 */

namespace twitter {
class Twitter {
public:
  Twitter() {}

  void postTweet(int userId, int tweetId) {
    if (tweets.contains(userId)) {
      auto &userTweets = tweets[userId];
      userTweets.push_back({tweetId, time++});
    }
    tweets.insert({userId, {{tweetId, time++}}});
  }

  std::vector<int> getNewsFeed(int userId) {
    std::vector<std::pair<int, size_t>> currentTweets;
    std::vector<int> fetchFrom = {userId};
    if (followees.contains(userId)) {
      fetchFrom.insert(fetchFrom.end(), followees[userId].cbegin(),
                       followees[userId].cend());
    }
    for (auto followeeId : fetchFrom) {
      if (tweets.contains(followeeId)) {
        currentTweets.insert(currentTweets.end(), tweets[followeeId].cbegin(),
                             tweets[followeeId].cend());
      }
    }
    std::ranges::sort(currentTweets,
                      [](std::pair<int, size_t> a, std::pair<int, size_t> b) {
                        return a.second > b.second;
                      });
    auto view = currentTweets | std::views::take(10) |
                std::views::transform(
                    [](std::pair<int, size_t> &pair) { return pair.first; });
    return std::vector(view.cbegin(), view.cend());
  }

  void follow(int followerId, int followeeId) {
    if (followees.contains(followerId)) {
      auto &userFollowees = followees[followerId];
      if (std::ranges::none_of(userFollowees,
                               [followeeId](int storedFolloweeId) {
                                 return followeeId == storedFolloweeId;
                               })) {
        userFollowees.push_back(followeeId);
      }
    }
    followees.insert({followerId, {followeeId}});
  }

  void unfollow(int followerId, int followeeId) {
    if (followees.contains(followerId)) {
      std::erase(followees[followerId], followeeId);
    }
  }

  static void test() {

    Twitter *obj = new Twitter();
    obj->postTweet(1, 5);
    std::vector<int> out1 = {5};
    assert(obj->getNewsFeed(1) == out1);
    obj->follow(1, 2);
    obj->postTweet(2, 6);
    std::vector<int> out2 = {6, 5};
    assert(obj->getNewsFeed(1) == out2);
    obj->unfollow(1, 2);
    std::vector<int> out3 = {5};
    assert(obj->getNewsFeed(1) == out3);
  }

private:
  // userId -> [ followeesIds ]
  std::map<int, std::vector<int>> followees;
  // userId -> [ (tweetsId, time) ]
  std::map<int, std::vector<std::pair<int, size_t>>> tweets;
  size_t time = 0;
};

} // namespace twitter

int main() {
  bank::Bank::test();
  twitter::Twitter::test();

  std::printf("Completed\n");
}
