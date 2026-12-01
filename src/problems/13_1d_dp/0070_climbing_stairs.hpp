#pragma once
// ============================================================================
// 70. Climbing Stairs                                                [Easy]
// https://leetcode.com/problems/climbing-stairs/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// You're climbing a staircase with n steps, taking 1 or 2 steps at a time.
// Return the number of distinct ways to reach the top.
//
// Example 1: n = 2  ->  2   (1+1, 2)
// Example 2: n = 3  ->  3   (1+1+1, 1+2, 2+1)
//
// Constraints: 1 <= n <= 45.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: To reach step i, the last move was either 1 step (from i - 1)
//             or 2 steps (from i - 2), so ways(i) = ways(i - 1) + ways(i - 2)
//             (Fibonacci). Only the last two values are needed, so keep two
//             variables and move them up one step at a time.
//   Time: O(n) - one pass from step 1 up to step n.
//   Space: O(1) - only two variables.
// ============================================================================

namespace lc0070 {

class Solution {
public:
    int climbStairs(int n) {
        int prev = 1;   // ways to reach step 0
        int curr = 1;   // ways to reach step 1

        for (int step = 2; step <= n; step++) {
            int next = curr + prev;
            prev = curr;
            curr = next;
        }

        return curr;    // ways to reach step n
    }
};

}  // namespace lc0070
