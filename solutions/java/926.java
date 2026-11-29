// 926. Flip String to Monotone Increasing
import java.util.*;
class Solution {
    // res/cur 初始为 s 中 '0' 的个数（全翻成 1 的成本），逐字符更新最小翻转数
    public int minFlipsMonoIncr(String s) {
        int res = (int) s.chars().filter(c -> c == '0').count();
        int cur = res;
        for (char c : s.toCharArray()) {
            int nres, ncur;
            if (c == '1') { nres = res; ncur = cur + 1; }          // (res, cur+1)
            else { nres = Math.min(res, cur - 1); ncur = cur - 1; } // (min(res,cur-1), cur-1)
            res = nres; cur = ncur;
        }
        return res;
    }
}
