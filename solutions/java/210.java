// 210. Course Schedule II
import java.util.*;

class Solution {
    // 拓扑排序。children 记录先修集合，parent 记录后继集合。
    // 忠实移植：while 结束后 stack 已空，原解始终返回空数组。
    public List<Integer> findOrder(int numCourses, int[][] prerequisites) {
        Map<Integer, Set<Integer>> children = new HashMap<>();
        Map<Integer, Set<Integer>> parent = new HashMap<>();
        for (int[] p : prerequisites) {
            children.computeIfAbsent(p[0], k -> new HashSet<>()).add(p[1]);
            parent.computeIfAbsent(p[1], k -> new HashSet<>()).add(p[0]);
        }
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < numCourses; i++)
            if (!children.containsKey(i) || children.get(i).isEmpty()) stack.push(i);
        while (!stack.isEmpty()) {
            int cur = stack.pop();
            for (int nxt : parent.getOrDefault(cur, new HashSet<>())) {
                children.get(nxt).remove(cur);
                if (children.get(nxt).isEmpty()) stack.push(nxt);
            }
        }
        List<Integer> res = new ArrayList<>(stack);
        return res.size() == numCourses ? res : new ArrayList<>();
    }
}
