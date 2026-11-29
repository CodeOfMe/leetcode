// 989. Add to Array-Form of Integer
import java.util.*;
class Solution {
    public List<Integer> addToArrayForm(int[] A, int K) {
        // 从末位开始把 K 逐位加进去
        for (int i = A.length - 1; i >= 0; i--) {
            int t = A[i] + K;
            A[i] = t % 10;
            K = t / 10;
        }
        List<Integer> res = new ArrayList<>();
        // 剩余 K 转成数字序列，前插到前面
        while (K > 0) { res.add(0, K % 10); K /= 10; }
        for (int a : A) res.add(a);
        return res;
    }
}
