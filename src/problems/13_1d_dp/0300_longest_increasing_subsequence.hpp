#pragma once
// ============================================================================
// 300. Longest Increasing Subsequence                              [Medium]
// https://leetcode.com/problems/longest-increasing-subsequence/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Given an integer array, return the length of its longest strictly increasing
// subsequence (elements in order, not necessarily next to each other).
//
// Example 1: nums = [10,9,2,5,3,7,101,18]  ->  4   ([2,3,7,101])
// Example 2: nums = [0,1,0,3,2,3]          ->  4
// Example 3: nums = [7,7,7,7,7,7,7]        ->  1
//
// Constraints: 1 <= n <= 2500; -10^4 <= nums[i] <= 10^4.
// Follow-up:   O(n log n) time.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: lis[i] = length of the longest increasing subsequence that
//             ends at nums[i]. Every element alone has length 1. For each
//             earlier j with nums[j] < nums[i], nums[i] can extend that
//             subsequence: lis[i] = max(lis[i], lis[j] + 1).
//             The answer is the largest lis[i], because the longest
//             subsequence can end anywhere.
//   Time: O(n^2) - every i looks at every earlier j.
//   Space: O(n) - the lis array.
//   Follow-up: O(n log n) keeps tails[k] = smallest value that can end an
//              increasing subsequence of length k + 1, and places each
//              number with std::lower_bound; the answer is tails.size().
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0300 {

class Solution {
public:
    int lengthOfLIS(std::vector<int>& nums) {
        int n = nums.size();

        // lis[i] = longest increasing subsequence ending at nums[i]
        std::vector<int> lis(n, 1);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    lis[i] = std::max(lis[i], lis[j] + 1);
                }
            }
        }

        return *std::max_element(lis.begin(), lis.end());
    }
};

}  // namespace lc0300
