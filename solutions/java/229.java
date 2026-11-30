// 229. Majority Element II
import java.util.*;
class Solution {
    // 摩尔投票法找出现次数超过 n/3 的元素（最多两个候选），再用 count 验证
    public List<Integer> majorityElement(int[] nums) {
        int c1 = 0, c2 = 1, cnt1 = 0, cnt2 = 0;
        for (int num : nums) {
            if (num == c1) cnt1++;
            else if (num == c2) cnt2++;
            else if (cnt1 == 0) { c1 = num; cnt1 = 1; }
            else if (cnt2 == 0) { c2 = num; cnt2 = 1; }
            else { cnt1--; cnt2--; }
        }
        List<Integer> res = new ArrayList<>();
        for (int c : new int[]{c1, c2}) {
            int cnt = 0;
            for (int v : nums) if (v == c) cnt++;
            if (cnt > nums.length / 3) res.add(c);
        }
        return res;
    }
}
