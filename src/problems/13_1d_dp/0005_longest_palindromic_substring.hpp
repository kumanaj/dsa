#pragma once
// ============================================================================
// 5. Longest Palindromic Substring                                 [Medium]
// https://leetcode.com/problems/longest-palindromic-substring/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Given a string, return its longest substring that reads the same forwards and
// backwards. If there's a tie, any of the longest ones is accepted.
//
// Example 1: s = "babad"  ->  "bab"   ("aba" is also accepted)
// Example 2: s = "cbbd"   ->  "bb"
//
// Constraints: 1 <= s.length <= 1000; digits and English letters.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Key fact: s[l..r] is a palindrome when s[l] == s[r] and
//             s[l+1..r-1] is a palindrome (an empty or 1-char middle counts).
//             So expand outwards from each centre: n odd centres (i, i) and
//             n-1 even centres (i, i+1). When the expansion stops, left and
//             right are one step past the palindrome, so its length is
//             right - left - 1. Its start is i - (len - 1) / 2 for both kinds
//             of centre. Keep the best start and length, and call substr once.
//   Time: O(n^2) - 2n-1 centres, each expands at most n/2 steps.
//   Space: O(1) - besides the returned string.
// ============================================================================

#include <algorithm>
#include <string>

namespace lc0005 {

class Solution {
public:
    std::string longestPalindrome(std::string s) {
        int n = s.size();
        int longest_start = 0, longest_length = 0;

        for (int i = 0; i < n; i++) {
            int odd_length = length_from(s, i, i);        // odd length, centre at i
            int even_length = length_from(s, i, i + 1);   // even length, centre between i and i+1
            int new_longest_length = std::max(odd_length, even_length);

            if (new_longest_length > longest_length) {
                longest_length = new_longest_length;
                longest_start = i - (new_longest_length - 1) / 2;
            }
        }

        return s.substr(longest_start, longest_length);
    }

private:
    // Expand outwards from [left, right] and return the length of the
    // palindrome around this centre (0 if s[left] != s[right]).
    int length_from(const std::string& s, int left, int right) {
        int n = s.size();

        while (left >= 0 && right < n && s[left] == s[right]) {
            left--;
            right++;
        }

        return right - left - 1;   // left and right went one step too far
    }
};

}  // namespace lc0005
