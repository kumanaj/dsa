#pragma once
// ============================================================================
// 213. House Robber II                                             [Medium]
// https://leetcode.com/problems/house-robber-ii/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Same as House Robber, but the houses are in a circle, so the first and last
// houses are also adjacent. Return the most money you can rob without robbing
// two adjacent houses.
//
// Example 1: nums = [2,3,2]    ->  3   (can't take both 2s; they're adjacent)
// Example 2: nums = [1,2,3,1]  ->  4
// Example 3: nums = [1,2,3]    ->  3
//
// Constraints: 1 <= n <= 100; 0 <= nums[i] <= 1000.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: On a circle, house 0 and house n-1 can't both be robbed, so
//             solve the street problem (House Robber 198) twice and take the
//             larger answer: once on houses 0..n-2 (skip the last) and once
//             on houses 1..n-1 (skip the first).
//             rob_range is the 198 loop on [start, end): prev and curr both
//             start at 0, next = max(curr, prev + nums[i]).
//             One house is the only special case (both ranges would be empty).
//   Time: O(n) - two passes over the houses.
//   Space: O(1) - two variables per pass.
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0213 {

class Solution {
public:
    int rob(std::vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];
        return std::max(rob_range(nums, 0, n - 1),    // skip the last house
                        rob_range(nums, 1, n));       // skip the first house
    }

private:
    // House Robber 198 on houses [start, end).
    int rob_range(const std::vector<int>& nums, int start, int end) {
        int prev = 0;   // best from the houses before the previous one
        int curr = 0;   // best from the houses so far

        for (int i = start; i < end; i++) {
            int next = std::max(curr, prev + nums[i]);   // skip it, or rob it
            prev = curr;
            curr = next;
        }

        return curr;
    }
};

}  // namespace lc0213
