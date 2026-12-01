#pragma once
// ============================================================================
// 198. House Robber                                                [Medium]
// https://leetcode.com/problems/house-robber/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// nums[i] is the money in house i along a street. You can't rob two adjacent
// houses. Return the most money you can rob.
//
// Example 1: nums = [1,2,3,1]    ->  4    (houses 0 and 2)
// Example 2: nums = [2,7,9,3,1]  ->  12   (houses 0, 2 and 4)
//
// Constraints: 1 <= n <= 100; 0 <= nums[i] <= 400.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: f(i) = most money from houses 0..i.
//             At house i, either skip it (keep f(i-1)) or rob it, which
//             rules out house i-1 (nums[i] + f(i-2)):
//               f(i) = max(f(i-1), nums[i] + f(i-2))
//             Only the last two values are needed, so keep two variables.
//             Both start at 0 (no houses yet), so 1 or 2 houses need no
//             special case.
//   Time: O(n) - one pass over the houses.
//   Space: O(1) - only two variables.
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0198 {

class Solution {
public:
    int rob(std::vector<int>& nums) {
        int prev = 0;   // best from the houses before the previous one
        int curr = 0;   // best from all houses so far

        for (int money : nums) {
            int next = std::max(curr, prev + money);   // skip it, or rob it
            prev = curr;
            curr = next;
        }

        return curr;
    }
};

}  // namespace lc0198
