// 982. Triples with Bitwise AND Equal To Zero
import java.util.*;
class Solution {
    public int countTriplets(int[] A) {
        // 统计所有 a & b 的结果出现次数
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int a : A) for (int b : A) cnt.merge(a & b, 1, Integer::sum);
        // 对每个 a 与每个出现过的 k，若 a & k == 0 则累加计数
        long ans = 0;
        for (int a : A)
            for (Map.Entry<Integer, Integer> e : cnt.entrySet())
                if ((a & e.getKey()) == 0) ans += e.getValue();
        return (int) ans;
    }
}
