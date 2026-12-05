#pragma once
// ============================================================================
// 211. Design Add and Search Words Data Structure                  [Medium]
// https://leetcode.com/problems/design-add-and-search-words-data-structure/
// Lists:   Blind 75, NeetCode 150
// Pattern: Tries
// ----------------------------------------------------------------------------
// Implement a WordDictionary class:
//   WordDictionary()   creates an empty dictionary.
//   addWord(word)      adds word.
//   search(word)       true if some added word matches word, where each '.'
//                      in word matches any single letter.
//
// Example: addWord("bad"); addWord("dad"); addWord("mad");
//          search("pad") -> false; search("bad") -> true;
//          search(".ad") -> true;  search("b..") -> true
//
// Constraints: 1 <= word.length <= 25; addWord takes lowercase letters; search takes
//              lowercase letters or '.', with at most 2 dots; at most 10^4 calls.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Same trie as 208 (26 children + is_end per node); addWord is
//             208's insert. search needs a recursive helper because '.' can
//             match any child, so the search branches:
//               match(node, word, i) = can word[i..] be matched from node?
//                 i == word.size() -> node->is_end (must end on a whole word)
//                 word[i] == '.'   -> true if ANY non-null child matches i+1
//                 letter           -> follow that child (false if missing)
//             is_end is checked inside the recursion, so a branch only counts
//             if it ends on a complete word (with "abc" and "xb", ".b" must
//             not stop at node "ab").
//   Time: addWord O(L). search O(L) without dots; each '.' tries up to 26
//         branches, so at most 26^2 * L with LeetCode's limit of 2 dots.
//   Space: O(total letters added * 26) for the trie; O(L) recursion depth.
// ============================================================================

#include <string>

namespace lc0211 {

struct WordNode {
    WordNode* children[26] {nullptr};
    bool is_end = false;
};

class WordDictionary {
public:
    WordDictionary() : root(new WordNode()) { }

    ~WordDictionary() {
        free_node(root);
    }

    // Disable copy
    WordDictionary(const WordDictionary&) = delete;
    WordDictionary& operator=(const WordDictionary&) = delete;

    void addWord(std::string word) {
        WordNode* current = root;
        for (char c : word) {
            int index = c - 'a';
            if (!current->children[index]) {
                current->children[index] = new WordNode();
            }
            current = current->children[index];
        }
        current->is_end = true;
    }

    bool search(std::string word) {
        return match(root, word, 0);
    }

private:
    WordNode* root;

    // Delete a node and everything below it: children first, then the node.
    void free_node(WordNode* node) {
        if (!node) return;
        for (WordNode* child : node->children) {
            free_node(child);
        }
        delete node;
    }

    // Can word[i..] be matched starting from node? '.' matches any one letter.
    bool match(WordNode* node, const std::string& word, size_t i) {
        if (i == word.size()) {
            return node->is_end;   // must end on a complete word
        }

        if (word[i] == '.') {
            // Try every child; stop at the first branch that matches.
            for (WordNode* child : node->children) {
                if (child && match(child, word, i + 1)) {
                    return true;
                }
            }
            return false;
        }

        WordNode* child = node->children[word[i] - 'a'];
        return child != nullptr && match(child, word, i + 1);
    }
};

}  // namespace lc0211
