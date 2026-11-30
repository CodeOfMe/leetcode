// 274. H-Index
import java.util.*;
class Solution {
    public int hIndex(int[] citations) {
        // 升序排序后，从左往右找第一个满足 len-i <= citations[i] 的位置
        Arrays.sort(citations);
        int n = citations.length;
        for (int i = 0; i < n; i++) {
            if (n - i <= citations[i]) return n - i;
        }
        return 0;
    }
}
