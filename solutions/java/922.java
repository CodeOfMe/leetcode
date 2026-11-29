// 922. Sort Array By Parity II
import java.util.*;
class Solution {
    public int[] sortArrayByParityII(int[] A) {
        // 分离出偶数和奇数列表
        List<Integer> even = new ArrayList<>(), odd = new ArrayList<>();
        for (int a : A) { if (a % 2 == 0) even.add(a); else odd.add(a); }
        int[] res = new int[A.length];
        // 索引偶取偶数、索引奇取奇数，均从末尾弹出（对齐 Python pop()）
        for (int i = 0; i < A.length; i++) {
            if (i % 2 == 0) res[i] = even.remove(even.size() - 1);
            else res[i] = odd.remove(odd.size() - 1);
        }
        return res;
    }
}
