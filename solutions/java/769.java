// 769. Max Chunks To Make Sorted
import java.util.*;
class Solution {
    // 遍历维护已遍历最大值 maxSeen 与计数 totalSeen，
    // 当 maxSeen == totalSeen-1 时说明左侧正好是 0..maxSeen，可切一个有序块。
    public int maxChunksToSorted(int[] arr) {
        int maxSeen = 0, totalSeen = 0, resCount = 0;
        for (int num : arr) {
            maxSeen = Math.max(maxSeen, num);   // 更新已遍历中的最大值
            totalSeen++;                         // 已遍历元素计数
            if (maxSeen == totalSeen - 1)        // 可以分割一个有序块
                resCount++;
        }
        return resCount;                         // 可分块的数量
    }
}
