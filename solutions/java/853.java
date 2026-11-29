// 853. Car Fleet
import java.util.*;

class Solution {
    // 按位置排序后从最靠近 target 的车开始统计车队数量
    public int carFleet(int target, int[] position, int[] speed) {
        int n = position.length;
        if (n == 0) return 0;
        // pos -> vel，对应 Python 的字典 s
        Map<Integer, Integer> s = new HashMap<>();
        for (int i = 0; i < n; i++) s.put(position[i], speed[i]);
        Arrays.sort(position);

        int res = 0;
        // 用栈模拟 position.pop()
        Deque<Integer> stack = new ArrayDeque<>();
        for (int p : position) stack.push(p);
        while (!stack.isEmpty()) {
            int cur = stack.pop();
            res++;
            while (!stack.isEmpty() &&
                   (double)(s.get(stack.peek()) - s.get(cur)) * (target - cur) / s.get(cur)
                       >= cur - stack.peek()) {
                stack.pop();
            }
        }
        return res;
    }
}
