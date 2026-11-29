// 565. Array Nesting
import java.util.*;
class Solution {
    // 沿 nums[i] 跳转构成若干环，返回最长环的长度
    public int arrayNesting(int[] nums) {
        boolean[] visited = new boolean[nums.length];
        int best = 0;
        for (int i = 0; i < nums.length; i++) {
            if (visited[i]) continue; // 该下标已属于某个处理过的环
            int start = i, len = 1;   // 环的第一个节点计数为 1
            visited[i] = true;
            while (nums[i] != start) { // 未回到起点就继续
                len++;                 // 增加当前环长度
                i = nums[i];           // 跳到下一个位置
                visited[i] = true;     // 标记新节点已访问
            }
            best = Math.max(best, len);
        }
        return best; // 所有环的最大长度
    }
}
