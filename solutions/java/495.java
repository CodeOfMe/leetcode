// 495. Teemo Attacking
import java.util.*;
class Solution {
    public int findPoisonedDuration(int[] timeSeries, int poisonDuration) {
        // 排序后逐段累加：每段贡献 (本次结束点 - 上一结束点)，重叠被裁剪。
        Arrays.sort(timeSeries);
        int result = 0, upperLimit = 0;
        for (int time : timeSeries) {
            if (time > upperLimit) upperLimit = time;
            result += time + poisonDuration - upperLimit;
            upperLimit = time + poisonDuration;
        }
        return result;
    }
}
