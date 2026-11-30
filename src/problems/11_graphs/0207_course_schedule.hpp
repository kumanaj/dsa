#pragma once
// ============================================================================
// 207. Course Schedule                                             [Medium]
// https://leetcode.com/problems/course-schedule/
// Lists:   Blind 75, NeetCode 150
// Pattern: Graphs
// ----------------------------------------------------------------------------
// There are numCourses courses, numbered 0 to numCourses - 1.
// prerequisites[i] = [a, b] means course b must be taken before course a.
// Return true if it's possible to finish every course.
//
// Example 1: numCourses = 2, prerequisites = [[1,0]]        ->  true
// Example 2: numCourses = 2, prerequisites = [[1,0],[0,1]]  ->  false   (each needs the other)
//
// Constraints: 1 <= numCourses <= 2000; 0 <= prerequisites.length <= 5000;
//              all pairs are unique.
// ----------------------------------------------------------------------------
// My notes (fill in after solving):
//   Approach: Courses are nodes, each prerequisite is a directed edge. Every
//             course can be finished exactly when the graph has no cycle.
//             DFS from every course with three states: UNVISITED, VISITING
//             (on the current path) and DONE. Reaching a VISITING course
//             means we looped back, so there is a cycle. DONE courses are
//             already known to be cycle-free and are skipped.
//   Time: O(V + E) - V = numCourses, E = prerequisites.size(); each course
//         and each edge is processed once.
//   Space: O(V + E) - the adjacency list, plus the state array and the
//          recursion stack, which can each hold up to V courses.
// ============================================================================

#include <vector>

namespace lc0207 {

class Solution {
public:
    bool canFinish(int numCourses, std::vector<std::vector<int>>& prerequisites) {
        // Edge: course -> the course it needs first.
        graph.assign(numCourses, {});
        for (const auto& pre : prerequisites) {
            graph[pre[0]].push_back(pre[1]);
        }

        state.assign(numCourses, UNVISITED);
        for (int course = 0; course < numCourses; course++) {
            if (has_cycle(course)) return false;
        }
        return true;
    }

private:
    enum State { UNVISITED, VISITING, DONE };

    std::vector<std::vector<int>> graph;
    std::vector<State> state;

    bool has_cycle(int course) {
        if (state[course] == VISITING) return true;   // back on the current path
        if (state[course] == DONE) return false;      // already checked, no cycle

        state[course] = VISITING;
        for (int next : graph[course]) {
            if (has_cycle(next)) return true;
        }
        state[course] = DONE;
        return false;
    }
};

}  // namespace lc0207
