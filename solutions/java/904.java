// 904. Fruit Into Baskets
import java.util.*;
class Solution {
    // 滑动窗口：last 记录每种水果最后出现的位置。
    // 当已记录 2 种水果且当前水果是新种类时，丢弃最后出现最早的那种，
    // 左指针 i 移到该位置之后。res 取窗口最大长度。
    public int totalFruit(int[] tree) {
        int res = 0, i = 0;
        Map<Integer, Integer> last = new HashMap<>();
        for (int j = 0; j < tree.length; j++) {
            int val = tree[j];
            // 当前已记录 2 种且当前水果未出现过：丢弃最后出现最早的那种
            if (last.size() == 2 && !last.containsKey(val)) {
                int pre = Integer.MAX_VALUE;
                for (int p : last.values()) pre = Math.min(pre, p);
                i = pre + 1;
                last.remove(tree[pre]);
            }
            last.put(val, j);
            res = Math.max(res, j - i + 1);
        }
        return res;
    }
}
