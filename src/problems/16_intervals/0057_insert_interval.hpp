#pragma once
// ============================================================================
// 57. Insert Interval                                              [Medium]
// https://leetcode.com/problems/insert-interval/
// Lists:   Blind 75, NeetCode 150
// Pattern: Intervals
// ----------------------------------------------------------------------------
// intervals is a list of non-overlapping [start, end] intervals, sorted by
// start. Insert newInterval so the list stays sorted and non-overlapping,
// merging any intervals it overlaps (intervals that touch, like [1,5] and
// [5,7], count as overlapping). Return the resulting list.
//
// Example 1: intervals = [[1,3],[6,9]],                    newInterval = [2,5]  ->  [[1,5],[6,9]]
// Example 2: intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]  ->  [[1,2],[3,10],[12,16]]
//
// Constraints: 0 <= intervals.length <= 10^4; intervals are sorted by start and don't
//              overlap; 0 <= start <= end <= 10^5.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: The list is sorted, so relative to newInterval = [start, end]
//             it splits into three groups, handled by three loops in order:
//               1. Ends before start (intervals[i][1] < start) -> keep.
//               2. Overlaps (intervals[i][0] <= end)            -> merge into
//                  [start, end], which keeps growing; then add it once.
//               3. Everything left starts after end             -> keep.
//             "Keep the ones before, merge the ones that overlap, keep the
//             ones after." Strict < in phase 1 and <= in phase 2 make
//             touching intervals ([1,5], [5,7]) merge.
//   Time: O(n) - i only moves forward, so each interval is visited once.
//   Space: O(n) - the result list.
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0057 {

class Solution {
public:
    std::vector<std::vector<int>> insert(std::vector<std::vector<int>>& intervals, std::vector<int>& newInterval) {
        std::vector<std::vector<int>> result;
        int start = newInterval[0], end = newInterval[1];
        size_t i = 0, n = intervals.size();

        // 1. Intervals that end before the new one starts: keep them.
        while (i < n && intervals[i][1] < start) {
            result.push_back(intervals[i]);
            i++;
        }

        // 2. Intervals that overlap the new one: merge them into [start, end].
        while (i < n && intervals[i][0] <= end) {
            start = std::min(start, intervals[i][0]);
            end = std::max(end, intervals[i][1]);
            i++;
        }
        result.push_back({start, end});

        // 3. Intervals that start after the new one ends: keep them.
        while (i < n) {
            result.push_back(intervals[i]);
            i++;
        }

        return result;
    }
};

}  // namespace lc0057
