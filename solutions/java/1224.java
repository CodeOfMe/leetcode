// 1224. Maximum Equal Frequency
import java.util.*;
class Solution {
    public int maxEqualFreq(int[] nums) {
        // cnt[num]: num 的出现次数；dic[f]: 出现次数为 f 的数字个数
        // TreeMap 的键天然有序，对应 Python 里 sorted(dic.keys())
        Map<Integer, Integer> cnt = new HashMap<>();
        TreeMap<Integer, Integer> dic = new TreeMap<>();

        for (int x : nums) cnt.merge(x, 1, Integer::sum);
        for (int c : cnt.values()) dic.merge(c, 1, Integer::sum);

        // 检查是否可以通过去掉最后一个元素使所有数字的出现次数相同，
        // 或者只剩一个出现次数为 1 的独特数字
        // okay 检查
        // (见下方调用处的 helper)
        int n = nums.length;
        int l = n;
        for (int idx = n - 1; idx >= 0; idx--) {
            int num = nums[idx];
            if (okay(dic)) return l;
            int f = cnt.get(num);
            dic.put(f, dic.get(f) - 1);          // dic[cnt[num]] -= 1
            if (dic.get(f) == 0) dic.remove(f);  // 归零则 pop
            cnt.put(num, f - 1);
            if (f - 1 > 0) dic.merge(f - 1, 1, Integer::sum);
            l -= 1;
            if (okay(dic)) return l;
        }
        return 0;
    }

    static boolean okay(TreeMap<Integer, Integer> dic) {
        if (dic.size() == 1) {
            Map.Entry<Integer, Integer> e = dic.firstEntry();
            if (e.getKey() == 1 || e.getValue() == 1) return true;
        }
        if (dic.size() == 2) {
            List<Integer> keys = new ArrayList<>(dic.keySet());
            int c1 = keys.get(0), c2 = keys.get(1);
            if ((c2 - c1 == 1 && dic.get(c2) == 1) || (c1 == 1 && dic.getOrDefault(1, 0) == 1))
                return true;
        }
        return false;
    }
}
