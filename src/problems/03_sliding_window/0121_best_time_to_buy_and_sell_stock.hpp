#pragma once
// ============================================================================
// 121. Best Time to Buy and Sell Stock                               [Easy]
// https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
// Lists:   Blind 75, NeetCode 150
// Pattern: Sliding Window
// ----------------------------------------------------------------------------
// prices[i] is a stock's price on day i. Buy on one day and sell on a later
// day. Return the largest profit you can make, or 0 if no trade makes money.
//
// Example 1: prices = [7,1,5,3,6,4]  ->  5   (buy at 1, sell at 6)
// Example 2: prices = [7,6,4,3,1]    ->  0   (prices only fall)
//
// Constraints: 1 <= n <= 10^5; 0 <= prices[i] <= 10^4.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Use two pointers to track left, right and start from first element.
//             Iterate right through items.
//             Move left to right if current right price is smaller than left price.
//             Only update max profit if current delta is higher.
//   Time: O(n) - Only linearly iterating over items
//   Space: O(1) - Only used 2 pointers for left, right
// ============================================================================

#include <vector>
#include <algorithm>

namespace lc0121 {

class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int max_profit = 0;

        for (size_t left = 0, right = 0; right < prices.size(); ++right) {
            if (prices[right] < prices[left]) {
                //Only move left to right, if the current(right) price is less than left.
                left = right;
            } else {
                // Only update max_profit if the current delta is higher.
                max_profit = std::max(max_profit, (prices[right] - prices[left]));
            }
        }

        return max_profit;
    }
};

}  // namespace lc0121
