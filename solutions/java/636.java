// 636. Exclusive Time of Functions
import java.util.*;
class Solution {
    // 用栈维护正在运行的任务，记录开始时间与已累计子任务时间。
    public List<Integer> exclusiveTime(int n, List<String> logs) {
        List<Integer> res = new ArrayList<>(Collections.nCopies(n, 0));
        Deque<int[]> stack = new ArrayDeque<>(); // [start_time, prev_exec_time]
        for (String log : logs) {
            String[] info = log.split(":");
            int id = Integer.parseInt(info[0]);
            int time = Integer.parseInt(info[2]);
            if (info[1].equals("start")) {
                stack.push(new int[]{time, 0});
            } else {
                int[] top = stack.pop();
                int duration = time - top[0] + 1;
                res.set(id, res.get(id) + duration - top[1]);
                if (!stack.isEmpty()) {
                    stack.peek()[1] += duration;
                }
            }
        }
        return res;
    }
}
