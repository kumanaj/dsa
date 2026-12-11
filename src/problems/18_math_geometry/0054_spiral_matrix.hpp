#pragma once
// ============================================================================
// 54. Spiral Matrix                                                [Medium]
// https://leetcode.com/problems/spiral-matrix/
// Lists:   Blind 75, NeetCode 150
// Pattern: Math & Geometry
// ----------------------------------------------------------------------------
// Given an m x n matrix, return its elements in spiral order: along the top row
// left to right, down the right column, back along the bottom row, up the left
// column, then the same again on the inner part.
//
// Example 1: matrix = [[1,2,3],[4,5,6],[7,8,9]]           ->  [1,2,3,6,9,8,7,4,5]
// Example 2: matrix = [[1,2,3,4],[5,6,7,8],[9,10,11,12]]  ->  [1,2,3,4,8,12,11,10,9,5,6,7]
//
// Constraints: 1 <= m, n <= 10; -100 <= matrix[i][j] <= 100.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: four inclusive boundaries (top, bottom, left, right) around the
//             part not visited yet. Each lap walks the four edges and moves
//             each boundary inwards after its edge, until the boundaries cross.
//   Time: O(m*n)   Space: O(1) extra (not counting the output)
//
//   | Step | Walk                         | Then     |
//   |------|------------------------------|----------|
//   | 1    | top row, left -> right       | top++    |
//   | 2    | right column, top -> bottom  | right--  |
//   | 3    | bottom row, right -> left    | bottom-- |
//   | 4    | left column, bottom -> top   | left++   |
//
//   Example 1:
//     1 2 3      Lap 1: top row 1 2 3, right col 6 9,
//     4 5 6             bottom row 8 7, left col 4
//     7 8 9      Lap 2: top row 5, then the boundaries cross
//     Result: 1 2 3 6 9 8 7 4 5
//
//   Trap: steps 3 and 4 walk backwards. If only one row or column is left,
//   they would revisit cells ([[1,2,3]] -> 1 2 3 2 1), so check
//   top <= bottom before step 3 and left <= right before step 4.
//   Boundaries are inclusive, so every comparison is <= or >=.
//
//   Alternative: walk with direction vectors (right, down, left, up) and turn
//   clockwise at the edge or at a visited cell. Needs an O(m*n) visited grid.
// ============================================================================

#include <vector>

namespace lc0054 {

class Solution {
public:
    std::vector<int> spiralOrder(std::vector<std::vector<int>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        int top = 0, left = 0, bottom = rows - 1, right = cols - 1;

        std::vector<int> result;
        while (top <= bottom && left <= right) {
            // Step 1: Move from left to right along top boundary
            for (int i = left; i <= right; i++) {
                result.push_back(matrix[top][i]);
            }
            top++;

            // Step 2: Move from top to bottom along right boundary
            for (int i = top; i <= bottom; i++) {
                result.push_back(matrix[i][right]);
            }
            right--;

            // Check if top has not passed bottom since top was incremented in Step 1.
            if (top <= bottom) {
                // Step 3: Move from right to left along bottom boundary
                for (int i = right; i >= left; i--) {
                    result.push_back(matrix[bottom][i]);
                }
            }
            bottom--;

            // Check if left has not passed right since right was decremented in Step 2.
            if (left <= right) {
                // Step 4: Move from bottom to top along left boundary
                for (int i = bottom; i >= top; i--) {
                    result.push_back(matrix[i][left]);
                }
            }
            left++;
        }

        return result;
    }
};

}  // namespace lc0054
