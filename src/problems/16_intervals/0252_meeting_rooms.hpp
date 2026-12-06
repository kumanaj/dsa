#pragma once
// ============================================================================
// 252. Meeting Rooms                                                 [Easy]
// https://leetcode.com/problems/meeting-rooms/  (LeetCode Premium)
// Free version: https://neetcode.io/problems/meeting-schedule
// Lists:   Blind 75, NeetCode 150
// Pattern: Intervals
// ----------------------------------------------------------------------------
// Given a list of meeting times, return true if one person could attend all of
// them (no two meetings overlap). A meeting that ends at the same time another
// starts, like (0,8) and (8,10), is not a conflict.
//
// Example 1: intervals = [(0,30),(5,10),(15,20)]  ->  false
// Example 2: intervals = [(5,8),(9,15)]           ->  true
//
// Constraints: 0 <= intervals.length <= 500; 0 <= start < end <= 10^6.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: The input isn't sorted, so sort by start. Then one person can
//             attend everything exactly when each meeting starts at or after
//             the previous one ends (<=, so back-to-back is fine). Keep
//             last_end, move it forward after each meeting that fits, and
//             return false at the first conflict. 0 meetings -> true.
//   Time: O(n log n) - the sort dominates; the check is O(n).
//   Space: O(1) extra (plus O(log n) inside std::sort).
// ============================================================================

#include <algorithm>
#include <vector>

namespace lc0252 {

// NeetCode's interval type for this problem (LeetCode's Premium version uses std::vector<std::vector<int>>).
class Interval {
public:
    int start, end;
    Interval(int start, int end) {
        this->start = start;
        this->end = end;
    }
};

class Solution {
public:
    bool canAttendMeetings(std::vector<Interval>& intervals) {
        if (intervals.empty()) return true;

        std::sort(intervals.begin(), intervals.end(),
                  [](const Interval& a, const Interval& b) { return a.start < b.start; });

        int last_end = intervals[0].end;

        for (size_t i = 1; i < intervals.size(); i++) {
            if (last_end <= intervals[i].start) {
                last_end = intervals[i].end;
            } else {
                return false;
            }
        }

        return true;
    }
};

}  // namespace lc0252
