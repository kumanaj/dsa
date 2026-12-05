#pragma once
// ============================================================================
// 208. Implement Trie (Prefix Tree)                                [Medium]
// https://leetcode.com/problems/implement-trie-prefix-tree/
// Lists:   Blind 75, NeetCode 150
// Pattern: Tries
// ----------------------------------------------------------------------------
// Implement a Trie class:
//   Trie()                     creates an empty trie.
//   insert(word)               adds word.
//   search(word)               true if word was inserted.
//   startsWith(prefix)         true if any inserted word starts with prefix.
//
// Example: insert("apple"); search("apple") -> true; search("app") -> false;
//          startsWith("app") -> true; insert("app"); search("app") -> true
//
// Constraints: 1 <= word.length, prefix.length <= 2000; lowercase English letters;
//              at most 3 * 10^4 calls in total.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Each node has 26 child pointers (one per letter) and is_end,
//             which marks that a word ends at this node.
//               insert:     walk down letter by letter, creating missing
//                           nodes; mark the last node is_end.
//               search:     walk down; true only if every letter exists and
//                           the last node is_end ("app" vs "apple").
//               startsWith: walk down; true if every letter exists.
//             search and startsWith share find_node, which returns the node
//             at the end of a string or nullptr. The destructor frees every
//             node (children first), and copying is disabled.
//   Time: O(L) per operation, L = length of the word or prefix.
//   Space: O(total letters inserted * 26) in the worst case (26 pointers
//          per node).
// ============================================================================

#include <string>

namespace lc0208 {

struct TrieNode {
    TrieNode* children[26] {nullptr};
    bool is_end = false;
};

class Trie {
public:
    Trie() : root(new TrieNode()) { }

    ~Trie() {
        free_node(root);
    }

    // Disable copy
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(std::string word) {
        TrieNode* current = root;
        for (char c : word) {
            int index = c - 'a';
            if (!current->children[index]) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
        current->is_end = true;
    }

    bool search(std::string word) {
        TrieNode* node = find_node(word);
        return node && node->is_end;
    }

    bool startsWith(std::string prefix) {
        return find_node(prefix) != nullptr;
    }

private:
    TrieNode* root;

    // Walk down the trie along s. Returns the node at the end of s,
    // or nullptr if some letter is missing.
    TrieNode* find_node(const std::string& s) {
        TrieNode* current = root;
        for (char c : s) {
            int index = c - 'a';
            if (!current->children[index]) return nullptr;
            current = current->children[index];
        }
        return current;
    }

    // Delete a node and everything below it: children first, then the node.
    void free_node(TrieNode* node) {
        if (!node) return;
        for (TrieNode* child : node->children) {
            free_node(child);
        }
        delete node;
    }
};

}  // namespace lc0208
