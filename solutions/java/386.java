// 386. Lexicographical Numbers
import java.util.*;
class Solution {
    // 忠实还原 Python：把 1..n 按字符串形式排序，返回整数列表
    public List<Integer> lexicalOrder(int n) {
        List<Integer> nums = new ArrayList<>();
        for (int i = 1; i <= n; i++) nums.add(i);
        nums.sort((a, b) -> String.valueOf(a).compareTo(String.valueOf(b)));
        return nums;
    }
}
