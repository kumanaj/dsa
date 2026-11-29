#pragma once
// ============================================================================
// 417. Pacific Atlantic Water Flow                                 [Medium]
// https://leetcode.com/problems/pacific-atlantic-water-flow/
// Lists:   Blind 75, NeetCode 150
// Pattern: Graphs
// ----------------------------------------------------------------------------
// heights is a grid of land heights. The Pacific Ocean touches the top and left
// edges, the Atlantic the bottom and right edges. Rain flows from a cell to a
// neighbouring cell (up, down, left, right) whose height is less than or equal
// to its own, and from edge cells into the ocean next to them. Return every
// cell [row, col] from which water can reach both oceans, in any order.
//
// Example 1: heights = [[1,2,2,3,5],
//                       [3,2,3,4,4],
//                       [2,4,5,3,1],
//                       [6,7,1,4,5],
//                       [5,1,1,2,4]]
//            ->  [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
// Example 2: heights = [[1]]  ->  [[0,0]]
//
// Constraints: 1 <= rows, cols <= 200; 0 <= heights[r][c] <= 10^5.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Search backwards from each ocean instead of from every cell:
//             water flows downhill, so from the ocean's border cells walk
//             uphill (to neighbours that are equal or higher) with DFS.
//             Pacific starts from the top row and left column, Atlantic from
//             the bottom row and right column. Return the cells both reach.
//   Time: O(rows * cols) - each cell is visited at most once per ocean.
//   Space: O(rows * cols) - two visited grids, and the recursion can go
//          as deep as the number of cells.
// ============================================================================

#include <vector>

namespace lc0417 {

class Solution {
public:
    std::vector<std::vector<int>> pacificAtlantic(std::vector<std::vector<int>>& heights) {
        int rows = heights.size(), cols = heights[0].size();
        std::vector<std::vector<bool>> pacific(rows, std::vector<bool>(cols, false));
        std::vector<std::vector<bool>> atlantic(rows, std::vector<bool>(cols, false));

        for (int c = 0; c < cols; c++) {
            // For each column, dfs first row for pacific and last row for atlantic
            dfs(heights, pacific, 0, c, heights[0][c]);
            dfs(heights, atlantic, rows - 1, c, heights[rows - 1][c]);
        }

        for (int r = 0; r < rows; r++) {
            // For each row, dfs first column for pacific and last column for atlantic
            dfs(heights, pacific, r, 0, heights[r][0]);
            dfs(heights, atlantic, r, cols - 1, heights[r][cols - 1]);
        }

        // Gather all cells that are both in pacific and atlantic
        std::vector<std::vector<int>> result;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (pacific[r][c] && atlantic[r][c]) {
                    result.push_back({r, c});
                }
            }
        }
        return result;
    }

private:
    void dfs(const std::vector<std::vector<int>>& heights,
             std::vector<std::vector<bool>>& visited,
             int src_row, int src_col,
             int prev_height) {
        int rows = heights.size(), cols = heights[0].size();

        if (src_row < 0 || src_row >= rows) return;
        if (src_col < 0 || src_col >= cols) return;
        if (visited[src_row][src_col]) return;
        if (heights[src_row][src_col] < prev_height) return;

        visited[src_row][src_col] = true;

        dfs(heights, visited, src_row + 1, src_col, heights[src_row][src_col]);
        dfs(heights, visited, src_row, src_col + 1, heights[src_row][src_col]);
        dfs(heights, visited, src_row - 1, src_col, heights[src_row][src_col]);
        dfs(heights, visited, src_row, src_col - 1, heights[src_row][src_col]);
    }
};

}  // namespace lc0417
