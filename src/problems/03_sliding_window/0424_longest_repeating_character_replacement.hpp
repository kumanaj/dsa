#pragma once
// ============================================================================
// 424. Longest Repeating Character Replacement                     [Medium]
// https://leetcode.com/problems/longest-repeating-character-replacement/
// Lists:   Blind 75, NeetCode 150
// Pattern: Sliding Window
// ----------------------------------------------------------------------------
// Given a string of uppercase letters and an integer k, you may change at most
// k characters to any other uppercase letter. Return the length of the longest
// substring that can be made of a single repeated letter.
//
// Example 1: s = "ABAB",    k = 2  ->  4   (change both A's or both B's)
// Example 2: s = "AABABBA", k = 1  ->  4   ("AABA" -> "AAAA")
//
// Constraints: 1 <= s.length <= 10^5; uppercase English letters; 0 <= k <= s.length.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Sliding window. A window can be turned into one letter if
//               window length - (count of its most frequent letter) <= k
//             (keep the most frequent letter, replace the rest).
//             Keep counts[26] for the window and max_count, the highest count
//             seen. Grow right one step at a time; while the window needs more
//             than k replacements, drop s[left] and move left forward.
//             max_count is never decreased when left moves: a stale value can
//             only keep the window from shrinking, never report a longer valid
//             answer, because the result only grows when max_count grows.
//   Time: O(n) - left and right each move at most n times.
//   Space: O(1) - 26 counters.
// ============================================================================

#include <algorithm>
#include <string>

namespace lc0424 {

class Solution {
public:
    int characterReplacement(std::string s, int k) {
        int n = s.size();
        int counts[26] = {};   // letter counts inside the window s[left..right]
        int max_count = 0;     // highest count of one letter seen in a window
        int longest_length = 0;
        int left = 0;

        for (int right = 0; right < n; right++) {
            max_count = std::max(max_count, ++counts[s[right] - 'A']);

            // Too many letters to replace: shrink from the left.
            while ((right - left + 1) - max_count > k) {
                counts[s[left] - 'A']--;
                left++;
            }

            longest_length = std::max(longest_length, right - left + 1);
        }

        return longest_length;
    }
};

}  // namespace lc0424
