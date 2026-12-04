#pragma once
// ============================================================================
// 33. Search in Rotated Sorted Array                               [Medium]
// https://leetcode.com/problems/search-in-rotated-sorted-array/
// Lists:   Blind 75, NeetCode 150
// Pattern: Binary Search
// ----------------------------------------------------------------------------
// A sorted array of distinct integers has been rotated at an unknown pivot.
// Return the index of target in it, or -1 if it isn't there, in O(log n) time.
//
// Example 1: nums = [4,5,6,7,0,1,2], target = 0  ->  4
// Example 2: nums = [4,5,6,7,0,1,2], target = 3  ->  -1
// Example 3: nums = [1],             target = 0  ->  -1
//
// Constraints: 1 <= n <= 5000; values are distinct; -10^4 <= nums[i], target <= 10^4.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Two steps, each a binary search I already know:
//               1. Find pivot, the index of the minimum (the 153 loop).
//                  Then L = nums[0..pivot-1] and R = nums[pivot..n-1] are
//                  both sorted, and every value in L is bigger than every
//                  value in R (nums[pivot-1] > nums[pivot] is the drop).
//               2. Pick the run that could hold target: L if
//                  nums[0] <= target <= nums[pivot-1], otherwise R
//                  (pivot == 0 means not rotated: R is the whole array).
//               3. Plain binary search in that run; -1 if not found.
//             Step 1 uses left < right (the minimum always exists); step 3
//             uses left <= right (target may not exist, so the last
//             element still needs a check).
//   Alternative (one pass): for any middle, one half is always sorted
//             (at most one drop). Only a sorted half can tell from its two
//             ends whether it holds target: if it does, search it,
//             otherwise search the other (unsorted) half, which is itself
//             a smaller rotated array.
//   Time: O(log n) - the range halves every step.
//   Space: O(1).
// ============================================================================

#include <vector>

namespace lc0033 {

class Solution {
public:
    int search(std::vector<int>& nums, int target) {
        int n = nums.size();

        // Step 1: Find the index of the minimum (same loop as 153).
        int left = 0, right = n - 1;
        while (left < right) {
            int middle = (left + right) / 2;
            if (nums[middle] < nums[right]) {
                right = middle;
            } else {
                left = middle + 1;
            }
        }
        // L = nums[0..pivot-1] and R = nums[pivot..n-1] are both sorted.
        // nums[pivot-1] > nums[pivot]: that's where the drop happens.
        int pivot = left;

        // Step 2: Pick the sorted run that could have the target.
        if (pivot > 0 && nums[0] <= target && target <= nums[pivot-1]) {
            left = 0;
            right = pivot - 1;
        } else {
            left = pivot;
            right = n - 1;
        }

        // Step 3: Plain binary search for target in that run.
        while (left <= right) {
            int middle = (left + right) / 2;
            if (nums[middle] == target) {
                return middle;
            } else if (nums[middle] < target) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }

        // If nothing found, return -1
        return -1;
    }
};

}  // namespace lc0033
