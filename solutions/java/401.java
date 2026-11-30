// 401. Binary Watch
import java.util.*;
class Solution {
    public List<String> readBinaryWatch(int num) {
        // 遍历小时 0..11 与分钟 0..59，统计二进制里 1 的个数之和等于 num 的组合
        List<String> res = new ArrayList<>();
        for (int h = 0; h < 12; h++) {
            for (int m = 0; m < 60; m++) {
                if (Integer.bitCount(h) + Integer.bitCount(m) == num) {
                    res.add(String.format("%d:%02d", h, m));
                }
            }
        }
        return res;
    }
}
