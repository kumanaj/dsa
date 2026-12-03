#pragma once
// ============================================================================
// 153. Find Minimum in Rotated Sorted Array                        [Medium]
// https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
// Lists:   Blind 75, NeetCode 150
// Pattern: Binary Search
// ----------------------------------------------------------------------------
// A sorted array of distinct integers has been rotated some number of times
// ([0,1,2,4,5,6,7] rotated 4 times is [4,5,6,7,0,1,2]). Return its smallest
// element in O(log n) time.
//
// Example 1: nums = [3,4,5,1,2]        ->  1
// Example 2: nums = [4,5,6,7,0,1,2]    ->  0
// Example 3: nums = [11,13,15,17]      ->  11   (rotated n times: back to sorted)
//
// Constraints: 1 <= n <= 5000; values are distinct; -5000 <= nums[i] <= 5000.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Binary search, comparing nums[middle] with nums[right]:
//             - nums[middle] < nums[right]: middle..right is sorted, so the
//               minimum is at middle or before it -> right = middle.
//             - otherwise: the drop is after middle, and middle (bigger than
//               nums[right]) can't be the minimum -> left = middle + 1.
//             Each step shrinks [left, right]; when left == right, that's
//             the minimum. Comparing with nums[left] doesn't work: the
//             minimum can be at left (e.g. an array that isn't rotated).
//   Why nums[middle] < nums[right] means middle..right is sorted:
//             A rotated sorted array is two increasing runs, A then B:
//
//               [4, 5, 6, 7, 0, 1, 2]
//                └── run A ─┘ └ run B ┘
//                         ↑
//                     the only "drop" (7 -> 0)
//
//             So it has at most one drop, and every value in A is bigger
//             than every value in B.
//             If the drop is inside middle..right, middle is in A and right
//             is in B, so nums[middle] > nums[right]. If it isn't, every
//             step goes up, so the section is sorted and
//             nums[middle] < nums[right]. The endpoints alone tell the two
//             cases apart. This needs distinct values: with duplicates
//             (LeetCode 154) equal endpoints say nothing, e.g. [1,1,1,0,1].
//   Time: O(log n) - the range halves every step.
//   Space: O(1).
// ============================================================================

#include <vector>

namespace lc0153 {

class Solution {
public:
    int findMin(std::vector<int>& nums) {
        int n = nums.size();
        int left = 0, right = n - 1;

        while (left < right) {
            int middle = (left + right) / 2;
            if (nums[middle] < nums[right]) {
                right = middle;
            } else {
                left = middle + 1;
            }
        }

        return nums[left];
    }
};

}  // namespace lc0153
