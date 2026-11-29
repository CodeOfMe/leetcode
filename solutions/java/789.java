// 789. Escape The Ghosts
import java.util.*;
class Solution {
    // 你能比所有幽灵更快到达目标则成功逃脱
    public boolean escapeGhosts(int[][] ghosts, int[] target) {
        int d = Math.abs(target[0]) + Math.abs(target[1]);   // 起点(原点)到目标的曼哈顿距离
        for (int[] g : ghosts) {
            // 任一幽灵能在你之前或同时到达目标，则失败
            if (Math.abs(g[0] - target[0]) + Math.abs(g[1] - target[1]) <= d) return false;
        }
        return true;
    }
}
