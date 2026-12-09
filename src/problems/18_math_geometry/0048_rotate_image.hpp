#pragma once
// ============================================================================
// 48. Rotate Image                                                 [Medium]
// https://leetcode.com/problems/rotate-image/
// Lists:   Blind 75, NeetCode 150
// Pattern: Math & Geometry
// ----------------------------------------------------------------------------
// Rotate an n x n matrix 90 degrees clockwise, in place: change the given
// matrix directly instead of building a new one.
//
// Example 1: matrix = [[1,2,3],
//                      [4,5,6],
//                      [7,8,9]]          ->  [[7,4,1],[8,5,2],[9,6,3]]
// Example 2: matrix = [[5,1,9,11],
//                      [2,4,8,10],
//                      [13,3,6,7],
//                      [15,14,12,16]]    ->  [[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]
//
// Constraints: 1 <= n <= 20; -1000 <= matrix[i][j] <= 1000.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: transpose the matrix (swap across the main diagonal), then
//             reverse each row.
//   Time: O(n^2)   Space: O(1)
//
//   Why it works: a 90 degree clockwise rotation moves (r, c) to (c, n-1-r).
//
//   | Step                     | What happens to (r, c) |
//   |--------------------------|------------------------|
//   | Transpose                | (r, c) -> (c, r)       |
//   | Reverse each row         | (c, r) -> (c, n-1-r)   |
//
//   Example 1:
//     original      transpose     reverse rows
//     1 2 3         1 4 7         7 4 1
//     4 5 6   ->    2 5 8   ->    8 5 2
//     7 8 9         3 6 9         9 6 3
//
//   The transpose loop starts at j = i + 1 so each pair is swapped once.
//   Starting at j = 0 swaps every pair twice and leaves the matrix unchanged.
//
//   Interview variations:
//     - Clockwise:         transpose, then reverse each row.
//     - Counter-clockwise: transpose, then reverse each column
//                          (or reverse the rows first, then transpose).
//     - 180 degrees:       reverse the rows, then reverse each row (no transpose).
//     - Alternative: rotate layer by layer, cycling 4 cells at a time
//       (top -> right -> bottom -> left) with one temp. Same O(n^2) / O(1),
//       but easier to get the indices wrong.
// ============================================================================

#include <algorithm>
#include <vector>
#include <utility>

namespace lc0048 {

class Solution {
public:
    void rotate(std::vector<std::vector<int>>& matrix) {
        int n = matrix.size();

        // Step 1: Transpose the matrix across main diagonal
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                std::swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Step 2: Reverse each row
        for (int i = 0; i < n; i++) {
            std::reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};

}  // namespace lc0048
