#pragma once
// ============================================================================
// 56. Merge Intervals                                              [Medium]
// https://leetcode.com/problems/merge-intervals/
// Lists:   Blind 75, NeetCode 150
// Pattern: Intervals
// ----------------------------------------------------------------------------
// Given a list of [start, end] intervals in any order, merge every group of
// overlapping intervals (touching ones like [1,4] and [4,5] count) and return
// the non-overlapping result.
//
// Example 1: intervals = [[1,3],[2,6],[8,10],[15,18]]  ->  [[1,6],[8,10],[15,18]]
// Example 2: intervals = [[1,4],[4,5]]                 ->  [[1,5]]
// Example 3: intervals = [[4,7],[1,4]]                 ->  [[1,7]]
//
// Constraints: 1 <= intervals.length <= 10^4; 0 <= start <= end <= 10^4.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Sort by start, so overlapping intervals end up next to each
//             other; then each interval only needs comparing with the last
//             merged one. One pass:
//               - starts after the last end -> start a new merged interval.
//               - otherwise (<=, so touching ones merge) -> widen the last
//                 end with max (an interval can sit inside the previous one,
//                 e.g. [1,10] then [2,3]).
//   Time: O(n log n) - the sort dominates; the merge pass is O(n).
//   Space: O(n) for the result (plus O(log n) inside std::sort).
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0056 {

class Solution {
public:
    std::vector<std::vector<int>> merge(std::vector<std::vector<int>>& intervals) {
        // Sort by start. The default sort (start, then end) works too: ties
        // don't matter, because equal starts always overlap and we take the
        // max end.
        std::sort(intervals.begin(), intervals.end(),
                  [](const std::vector<int>& a, const std::vector<int>& b) { return a[0] < b[0]; });

        std::vector<std::vector<int>> result = { intervals[0] };

        for (size_t i = 1; i < intervals.size(); i++) {
            if (intervals[i][0] > result.back()[1]) {
                // Starts after the last merged interval ends: a new interval.
                result.push_back(intervals[i]);
            } else {
                // Overlaps or touches: widen the last merged interval.
                result.back()[1] = std::max(result.back()[1], intervals[i][1]);
            }
        }

        return result;
    }
};

}  // namespace lc0056
