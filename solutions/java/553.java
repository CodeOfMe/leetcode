// 553. Optimal Division
import java.util.*;
class Solution {
    // 给定除法表达式，加括号使结果最大。规律：a/(b/c/d/...) 最大，故把除首元素外的全部包进括号
    public String optimalDivision(int[] nums) {
        int n = nums.length;
        // 只有一个数字，直接返回其字符串形式
        if (n == 1) return String.valueOf(nums[0]);
        // 两个数字，直接 a/b
        if (n == 2) return nums[0] + "/" + nums[1];
        // 长度大于 2：a/(b/c/d/...)
        StringBuilder inner = new StringBuilder();
        for (int i = 1; i < n; i++) {
            if (i > 1) inner.append("/");
            inner.append(nums[i]);
        }
        return nums[0] + "/(" + inner.toString() + ")";
    }
}
