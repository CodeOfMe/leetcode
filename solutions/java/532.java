// 532. K-diff Pairs in an Array
import java.util.*;
class Solution {
    // 忠实移植 Python 的字典计数逻辑。用 HashMap 记录每个数字出现次数。
    public int findPairs(int[] nums, int k) {
        Map<Integer, Integer> dic = new HashMap<>();
        int pair = 0;
        for (int num : nums) {
            long mk = (long)num - k, pk = (long)num + k;   // 防溢出
            boolean inMinus = (mk >= Integer.MIN_VALUE && mk <= Integer.MAX_VALUE) && dic.containsKey((int)mk);
            boolean inPlus = (pk >= Integer.MIN_VALUE && pk <= Integer.MAX_VALUE) && dic.containsKey((int)pk);
            boolean hasNum = dic.containsKey(num);
            boolean cond = (inMinus || inPlus) &&
                           (!hasNum || (k == 0 && dic.get(num) == 1)) && k >= 0;
            if (cond) {
                if (inMinus && k != 0) pair++;
                if (inPlus) pair++;
                if (hasNum) { dic.put(num, dic.get(num) + 1); continue; }
            }
            if (!hasNum) dic.put(num, 1);
        }
        return pair;
    }
}
