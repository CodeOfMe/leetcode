// 646. Maximum Length of Pair Chain
import java.util.*;

class Solution {
    // 按每对第二个值排序后贪心：前驱右值 < 当前左值即可延长链路
    public int findLongestChain(int[][] pairs) {
        Arrays.sort(pairs, (a, b) -> a[1] - b[1]);
        int res = 1, pre = pairs[0][1];
        for (int i = 1; i < pairs.length; i++) {
            if (pre < pairs[i][0]) {
                pre = pairs[i][1];
                res++;
            }
        }
        return res;
    }
}
