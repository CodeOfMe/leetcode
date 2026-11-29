// 841. Keys and Rooms
import java.util.*;
class Solution {
    public boolean canVisitAllRooms(List<List<Integer>> rooms) {
        // pool = 未访问房间集合，等价于未访问计数
        int n = rooms.size();
        boolean[] visited = new boolean[n];
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);
        int remain = n;
        while (!stack.isEmpty()) {
            int cur = stack.pop();
            if (!visited[cur]) { visited[cur] = true; remain--; } // pool.discard(当前)
            for (int nex : rooms.get(cur))
                if (!visited[nex]) stack.push(nex);               // nex 仍在 pool 才入栈
        }
        return remain == 0;
    }
}
