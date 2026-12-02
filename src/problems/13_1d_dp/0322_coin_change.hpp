#pragma once
// ============================================================================
// 322. Coin Change                                                 [Medium]
// https://leetcode.com/problems/coin-change/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Given coin denominations and an amount, return the fewest coins that add up
// to the amount, using any coin as many times as you like. Return -1 if the
// amount can't be made.
//
// Example 1: coins = [1,2,5], amount = 11  ->  3    (5 + 5 + 1)
// Example 2: coins = [2],     amount = 3   ->  -1
// Example 3: coins = [1],     amount = 0   ->  0
//
// Constraints: 1 <= coins.length <= 12; 1 <= coins[i] <= 2^31 - 1; 0 <= amount <= 10^4.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Greedy (largest coin first) is wrong: coins = [1,3,4],
//             amount = 6 gives 4+1+1 (3 coins) but 3+3 needs only 2.
//             So try every coin, bottom-up:
//               min_coins[a] = fewest coins that make amount a
//               min_coins[0] = 0
//               min_coins[a] = min over coins c <= a of 1 + min_coins[a - c]
//             amount + 1 stands for "impossible": no answer can need more
//             than amount coins (all 1s), and adding 1 to it can't overflow.
//   Time: O(amount * coins) - every amount tries every coin.
//   Space: O(amount) - one table entry per amount.
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0322 {

class Solution {
public:
    int coinChange(std::vector<int>& coins, int amount) {
        const int impossible = amount + 1;

        // min_coins[a] = fewest coins that make amount a
        std::vector<int> min_coins(amount + 1, impossible);
        min_coins[0] = 0;

        for (int a = 1; a <= amount; a++) {
            for (int coin : coins) {
                if (coin <= a) {
                    min_coins[a] = std::min(min_coins[a], 1 + min_coins[a - coin]);
                }
            }
        }

        return min_coins[amount] == impossible ? -1 : min_coins[amount];
    }
};

}  // namespace lc0322
