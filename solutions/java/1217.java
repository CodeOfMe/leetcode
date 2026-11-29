// 1217. Minimum Cost to Move Chips
import java.util.*;
class Solution {
    // 移动到同奇偶位置成本 0，跨奇偶成本 1；统计奇偶个数取较小者
    public int minCostToMoveChips(int[] position) {
        int odd = 0;
        for (int p : position) if (p % 2 != 0) odd++;
        int even = position.length - odd;
        return Math.min(odd, even);
    }
}
