// 414. Third Maximum Number
import java.util.*;

class Solution {
    // Python 版用 list(set(nums)) 去重，但集合遍历顺序不可复现；注释里把 s 描述为
    // 有序（末元素最大、倒数第三为第三大），故这里忠实实现为「去重 + 升序排序」。
    public int thirdMax(int[] nums) {
        int[] s = nums.clone();
        Arrays.sort(s);
        List<Integer> uniq = new ArrayList<>();
        for (int i = 0; i < s.length; i++) {
            if (i == 0 || s[i] != s[i - 1]) uniq.add(s[i]);
        }
        // 升序时末元素最大，Python 里的过滤分支不会触发，保留语义
        int n = uniq.size();
        if (n >= 3) return uniq.get(n - 3);
        return uniq.get(n - 1);
    }
}
