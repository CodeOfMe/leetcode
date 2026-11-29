// 491. Non-decreasing Subsequences
import java.util.*;
class Solution {
    public List<List<Integer>> findSubsequences(int[] nums) {
        // 用 Set 去重（ArrayList 按内容比较），忠实还原 Python 集合的增量构造：
        // 每来一个 num，把集合中“空或末尾<=num”的序列追加 num 后并回集合。
        Set<List<Integer>> subs = new HashSet<>();
        subs.add(new ArrayList<>());
        for (int num : nums) {
            List<List<Integer>> add = new ArrayList<>();
            for (List<Integer> sub : subs) {
                if (sub.isEmpty() || sub.get(sub.size() - 1) <= num) {
                    List<Integer> t = new ArrayList<>(sub);
                    t.add(num);
                    add.add(t);
                }
            }
            subs.addAll(add);
        }
        List<List<Integer>> res = new ArrayList<>();
        for (List<Integer> sub : subs) if (sub.size() >= 2) res.add(sub);
        return res;
    }
}
