// 387. First Unique Character in a String
import java.util.*;
class Solution {
    // 统计每个字符出现次数，第二次遍历找第一个计数为 1 的索引
    public int firstUniqChar(String s) {
        int[] cnt = new int[256];
        for (char c : s.toCharArray()) cnt[c]++;
        for (int i = 0; i < s.length(); i++)
            if (cnt[s.charAt(i)] == 1) return i;
        return -1;
    }
}
