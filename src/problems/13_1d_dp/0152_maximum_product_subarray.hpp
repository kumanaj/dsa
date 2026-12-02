#pragma once
// ============================================================================
// 152. Maximum Product Subarray                                    [Medium]
// https://leetcode.com/problems/maximum-product-subarray/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Given an integer array, return the largest product of any non-empty
// contiguous subarray. The answer fits in a 32-bit integer.
//
// Example 1: nums = [2,3,-2,4]  ->  6   ([2,3])
// Example 2: nums = [-2,0,-1]   ->  0   ([-2,-1] isn't contiguous)
//
// Constraints: 1 <= n <= 2 * 10^4; -10 <= nums[i] <= 10.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: A negative number turns the most negative product into the
//             largest one, so keep two arrays for subarrays ending at i:
//               max_products[i] = largest product, min_products[i] = smallest.
//             For each nums[i], both come from the same three candidates:
//               nums[i] alone (start fresh; also handles 0),
//               nums[i] * max_products[i-1], nums[i] * min_products[i-1].
//             The answer is the largest value in max_products.
//   Recurrence: M(i) = largest product ending at i, m(i) = smallest.
//               M(0) = m(0) = nums[0]
//               M(i) = max(x, x*M(i-1), x*m(i-1))   where x = nums[i]
//               m(i) = min(x, x*M(i-1), x*m(i-1))
//               answer = max over i of M(i)
//   Time: O(n) - one pass.
//   Space: O(n) - two arrays. Each step only reads index i-1, so
//          maxProductConstantSpace keeps just the previous values: O(1).
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0152 {

class Solution {
public:
    int maxProduct(std::vector<int>& nums) {
        std::vector<int> max_products(nums.size());   // largest product ending at i
        std::vector<int> min_products(nums.size());   // smallest product ending at i
        max_products[0] = nums[0];
        min_products[0] = nums[0];

        for (size_t i = 1; i < nums.size(); i++) {
            int with_max = nums[i] * max_products[i - 1];
            int with_min = nums[i] * min_products[i - 1];
            max_products[i] = std::max({nums[i], with_max, with_min});
            min_products[i] = std::min({nums[i], with_max, with_min});
        }

        return *std::max_element(max_products.begin(), max_products.end());
    }

    // Same idea with O(1) space: only the values at i-1 are needed.
    int maxProductConstantSpace(std::vector<int>& nums) {
        int max_here = nums[0];   // largest product of a subarray ending here
        int min_here = nums[0];   // smallest product of a subarray ending here
        int best = nums[0];

        for (size_t i = 1; i < nums.size(); i++) {
            int with_max = nums[i] * max_here;
            int with_min = nums[i] * min_here;
            max_here = std::max({nums[i], with_max, with_min});
            min_here = std::min({nums[i], with_max, with_min});
            best = std::max(best, max_here);
        }

        return best;
    }
};

}  // namespace lc0152
