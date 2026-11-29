// 60. Permutation Sequence
import java.util.*;
class Solution {
    public String getPermutation(int n, int k) {
        // 阶乘数系统：直接构造第 k 个排列
        int[] fact = new int[n + 1];
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
        List<Integer> nums = new ArrayList<>();
        for (int i = 1; i <= n; i++) nums.add(i);
        StringBuilder sb = new StringBuilder();
        k -= 1;
        for (int pos = 0; pos < n; pos++) {
            int idx = k / fact[n - 1 - pos];
            k %= fact[n - 1 - pos];
            sb.append(nums.get(idx));
            nums.remove(idx);
        }
        return sb.toString();
    }
}
