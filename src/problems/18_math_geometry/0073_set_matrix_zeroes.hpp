#pragma once
// ============================================================================
// 73. Set Matrix Zeroes                                            [Medium]
// https://leetcode.com/problems/set-matrix-zeroes/
// Lists:   Blind 75, NeetCode 150
// Pattern: Math & Geometry
// ----------------------------------------------------------------------------
// Given an m x n matrix, wherever an element is 0, set its entire row and
// column to 0. Do it in place. Only zeros in the original matrix count, not
// the ones you write.
//
// Example 1: matrix = [[1,1,1],[1,0,1],[1,1,1]]          ->  [[1,0,1],[0,0,0],[1,0,1]]
// Example 2: matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]    ->  [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
//
// Constraints: 1 <= m, n <= 200; -2^31 <= matrix[i][j] <= 2^31 - 1.
// Follow-up:   O(m*n) extra space is easy, O(m + n) is better. Can you do it with O(1)
//              extra space?
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: setZeroes (default) records which rows and which columns hold a
//             zero, then zeroes every cell whose row or column is marked.
//             setZeroesConstantSpace keeps those same flags in the matrix's own
//             first row/column, plus two booleans for the first row/column.
//   Time: O(m*n)   Space: O(m + n)  (O(1) for setZeroesConstantSpace)
//
//   | Approach                    | Time                    | Space  |
//   |-----------------------------|-------------------------|--------|
//   | Row/column flags (default)  | O(m*n)                  | O(m+n) |
//   | First row/column as markers | O(m*n)                  | O(1)   |
// ============================================================================

#include <vector>

namespace lc0073 {

class Solution {
public:
    // O(m + n) space: remember which rows and columns contain a zero
    void setZeroes(std::vector<std::vector<int>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        std::vector<bool> zeroRow(rows, false);
        std::vector<bool> zeroCol(cols, false);

        // Pass 1: remember which rows and columns have a zero
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (matrix[r][c] == 0) {
                    zeroRow[r] = true;
                    zeroCol[c] = true;
                }
            }
        }

        // Pass 2: a cell becomes zero if its row or its column is marked
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (zeroRow[r] || zeroCol[c]) {
                    matrix[r][c] = 0;
                }
            }
        }
    }

    // O(1) space: use the first row/column as the markers
    void setZeroesConstantSpace(std::vector<std::vector<int>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        bool firstRowHasZero = false;
        bool firstColHasZero = false;

        // 1. Check the first row and column before we overwrite them with markers
        for (int c = 0; c < cols; c++) {
            if (matrix[0][c] == 0) firstRowHasZero = true;
        }
        for (int r = 0; r < rows; r++) {
            if (matrix[r][0] == 0) firstColHasZero = true;
        }

        // 2. Use the first row/column as markers for the rest of the matrix
        for (int r = 1; r < rows; r++) {
            for (int c = 1; c < cols; c++) {
                if (matrix[r][c] == 0) {
                    matrix[r][0] = 0;   // mark this row
                    matrix[0][c] = 0;   // mark this column
                }
            }
        }

        // 3. Zero the inner cells using the markers
        for (int r = 1; r < rows; r++) {
            for (int c = 1; c < cols; c++) {
                if (matrix[r][0] == 0 || matrix[0][c] == 0) {
                    matrix[r][c] = 0;
                }
            }
        }

        // 4. Zero the first row/column last, so the markers aren't destroyed early
        if (firstRowHasZero) {
            for (int c = 0; c < cols; c++) matrix[0][c] = 0;
        }
        if (firstColHasZero) {
            for (int r = 0; r < rows; r++) matrix[r][0] = 0;
        }
    }
};

}  // namespace lc0073
