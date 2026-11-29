// 207. Course Schedule
import java.util.*;

class Solution {
    // 三色 DFS 检测环：-1 未访问，0 正在访问，1 已完全访问。
    private boolean cycle(int course, List<List<Integer>> route, int[] visited) {
        visited[course] = 0;
        for (int nxt : route.get(course)) {
            if (visited[nxt] == 0 || (visited[nxt] == -1 && cycle(nxt, route, visited)))
                return true;
        }
        visited[course] = 1;
        return false;
    }

    public boolean canFinish(int numCourses, int[][] prerequisites) {
        List<List<Integer>> route = new ArrayList<>();
        for (int i = 0; i < numCourses; i++) route.add(new ArrayList<>());
        for (int[] p : prerequisites) route.get(p[1]).add(p[0]);
        int[] visited = new int[numCourses];
        Arrays.fill(visited, -1);
        for (int i = 0; i < numCourses; i++)
            if (visited[i] == -1 && cycle(i, route, visited)) return false;
        return true;
    }
}
