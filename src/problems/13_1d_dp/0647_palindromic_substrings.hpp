#pragma once
// ============================================================================
// 647. Palindromic Substrings                                      [Medium]
// https://leetcode.com/problems/palindromic-substrings/
// Lists:   Blind 75, NeetCode 150
// Pattern: 1-D Dynamic Programming
// ----------------------------------------------------------------------------
// Given a string, return how many of its substrings are palindromes. Substrings
// at different positions count separately, even if their text is the same.
//
// Example 1: s = "abc"  ->  3   ("a", "b", "c")
// Example 2: s = "aaa"  ->  6   ("a" x3, "aa" x2, "aaa")
//
// Constraints: 1 <= s.length <= 1000; lowercase English letters.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Key fact: s[l..r] is a palindrome when s[l] == s[r] and
//             s[l+1..r-1] is a palindrome (an empty or 1-char middle counts).
//             So grow palindromes outwards from each centre: n odd centres
//             (one character) and n-1 even centres (between two characters).
//             Every successful expansion step is one more palindrome; stop at
//             the first mismatch, since nothing wider around that centre can
//             be a palindrome.
//   Time: O(n^2) - 2n-1 centres, each expands at most n/2 steps.
//   Space: O(1) - only a few indexes.
// ============================================================================

#include <string>

namespace lc0647 {

class Solution {
public:
    int countSubstrings(std::string s) {
        int result = 0;
        int n = s.size();

        for (int i = 0; i < n; i++) {
            result += count_from(s, i, i);       // odd length, centre at i
            result += count_from(s, i, i + 1);   // even length, centre between i and i+1
        }

        return result;
    }

private:
    // Expand outwards from [left, right] and count the palindromes found.
    int count_from(const std::string& s, int left, int right) {
        int n = s.size();
        int count = 0;

        while (left >= 0 && right < n && s[left] == s[right]) {
            count++;
            left--;
            right++;
        }

        return count;
    }
};

}  // namespace lc0647
