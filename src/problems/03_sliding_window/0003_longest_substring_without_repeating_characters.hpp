#pragma once
// ============================================================================
// 3. Longest Substring Without Repeating Characters                [Medium]
// https://leetcode.com/problems/longest-substring-without-repeating-characters/
// Lists:   Blind 75, NeetCode 150
// Pattern: Sliding Window
// ----------------------------------------------------------------------------
// Given a string, return the length of the longest substring (contiguous
// characters) in which no character appears twice.
//
// Example 1: s = "abcabcbb"  ->  3   ("abc")
// Example 2: s = "bbbbb"     ->  1   ("b")
// Example 3: s = "pwwkew"    ->  3   ("wke"; "pwke" is a subsequence, not a substring)
//
// Constraints: 0 <= s.length <= 5 * 10^4; letters, digits, symbols and spaces.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Sliding window s[left..right] with no repeated characters.
//             char_to_index holds exactly the chars in the window and their
//             indexes. Move right one step at a time; if s[right] is already
//             in the window, erase every char up to and including its old copy
//             and move left just past it. Then record s[right] and measure the
//             window: longest = max(longest, right - left + 1).
//   Time: O(n) - each char is added once and erased at most once, so the
//         erase loops add up to O(n) in total.
//   Space: O(min(n, alphabet size)) - the map holds at most one entry per
//          distinct char in the window.
// ============================================================================

#include <algorithm>
#include <string>
#include <unordered_map>

namespace lc0003 {

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        int n = s.size();
        int longest_length = 0;
        int left = 0;
        // char -> its index; holds exactly the chars in the window s[left..right]
        std::unordered_map<char, int> char_to_index;

        for (int right = 0; right < n; right++) {
            auto it = char_to_index.find(s[right]);
            if (it != char_to_index.end()) {
                // Copy the old index first: erasing below removes this key,
                // so `it` must not be used after the loop.
                int old_index = it->second;
                // Remove every char that leaves the window: s[left .. old_index].
                for (int i = left; i <= old_index; i++) {
                    char_to_index.erase(s[i]);
                }
                // move left to the character next to the existing char
                left = old_index + 1;
            }
            char_to_index[s[right]] = right;
            longest_length = std::max(longest_length, right - left + 1);
        }

        return longest_length;
    }
};

}  // namespace lc0003
