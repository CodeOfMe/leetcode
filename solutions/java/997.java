// 997. Find the Town Judge
import java.util.*;
class Solution {
    public int findJudge(int N, int[][] trust) {
        // 法官：出度 0 且入度 N-1。用度统计等价 Python Counter(most_common)。
        int[] indeg = new int[N + 1], outdeg = new int[N + 1];
        for (int[] t : trust) {
            outdeg[t[0]]++;
            indeg[t[1]]++;
        }
        for (int j = 1; j <= N; j++)
            if (outdeg[j] == 0 && indeg[j] == N - 1) return j;
        return -1;
    }
}
