// 874. Walking Robot Simulation
import java.util.*;

class Solution {
    // 方向 下/左/上/右，d 为当前方向索引；障碍物用 HashSet 查找
    public int robotSim(int[] commands, int[][] obstacles) {
        int[][] dirs = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
        Set<Long> obs = new HashSet<>();
        for (int[] o : obstacles) obs.add((long) o[0] * 1000000L + o[1]);

        int i = 0, j = 0, d = 3, mx = 0;
        for (int command : commands) {
            if (command == -2) {            // 右转
                d = (d + 1) % 4;
            } else if (command == -1) {     // 左转
                d = (d - 1 + 4) % 4;
            } else {
                int x = dirs[d][0], y = dirs[d][1];
                while (command > 0 && !obs.contains((long) (i + x) * 1000000L + (j + y))) {
                    i += x;
                    j += y;
                    command--;
                }
            }
            mx = Math.max(mx, i * i + j * j);
        }
        return mx;
    }
}
