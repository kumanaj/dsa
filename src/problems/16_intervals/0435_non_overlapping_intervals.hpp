#pragma once
// ============================================================================
// 435. Non-overlapping Intervals                                   [Medium]
// https://leetcode.com/problems/non-overlapping-intervals/
// Lists:   Blind 75, NeetCode 150
// Pattern: Intervals
// ----------------------------------------------------------------------------
// Given a list of [start, end] intervals, return the fewest intervals you must
// remove so that the rest don't overlap. Intervals that only touch at a point,
// like [1,2] and [2,3], do not overlap.
//
// Example 1: intervals = [[1,2],[2,3],[3,4],[1,3]]  ->  1   (remove [1,3])
// Example 2: intervals = [[1,2],[1,2],[1,2]]        ->  2
// Example 3: intervals = [[1,2],[2,3]]              ->  0
//
// Constraints: 1 <= intervals.length <= 10^5; -5 * 10^4 <= start < end <= 5 * 10^4.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Greedy. Sort by start, then walk through keeping last_end, the
//             end of the last interval kept:
//               - next starts at or after last_end (<=, touching is fine)
//                 -> keep it: last_end = its end.
//               - otherwise they overlap, so one of the two must go: count a
//                 removal and keep the one that ends first,
//                 last_end = min(last_end, its end). Ending earlier never
//                 hurts: anything that fits after the later end also fits
//                 after the earlier one.
//             Alternative: sort by end instead; then the kept interval always
//             ends first and no min is needed.
//   Time: O(n log n) - the sort dominates; the pass is O(n).
//   Space: O(1) extra (plus O(log n) inside std::sort).
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0435 {

class Solution {
public:
    int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) {
        // Sort by start. On an overlap, remove one interval and keep the one
        // that ends first (min end): it leaves the most room for the rest.
        std::sort(intervals.begin(), intervals.end(),
                  [](const std::vector<int>& a, const std::vector<int>& b) { return a[0] < b[0]; });

        int result = 0;
        int last_end = intervals[0][1];

        for (size_t i = 1; i < intervals.size(); i++) {
            if (last_end <= intervals[i][0]) {
                // the next interval is safe if it starts at or after the last end
                last_end = intervals[i][1];
            } else {
                // Overlap: one of the two intervals must go.
                result++;
                // Keep the one that ends earlier (it leaves more room), hence std::min.
                last_end = std::min(last_end, intervals[i][1]);
            }
        }

        return result;
    }
};

}  // namespace lc0435
