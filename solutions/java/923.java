// 923. 3Sum With Multiplicity
import java.util.*;
class Solution {
    static final long MOD = 1000000007L;

    public int threeSumMulti(int[] A, int target) {
        // 统计出现次数，keys 保持首次出现顺序（等价 Counter 的 keys）
        HashMap<Integer, Long> c = new HashMap<>();
        ArrayList<Integer> keys = new ArrayList<>();
        for (int x : A) {
            if (!c.containsKey(x) || c.get(x) == 0) { keys.add(x); c.put(x, 0L); }
            c.put(x, c.get(x) + 1);
        }
        long res = 0;
        // combinations_with_replacement(c, 2)：枚举两个值（可相同）
        for (int a = 0; a < keys.size(); a++)
            for (int b = a; b < keys.size(); b++) {
                int i = keys.get(a), j = keys.get(b);
                int k = target - i - j;
                if (i == j && j == k) {
                    long n = c.get(i);
                    res += n * (n - 1) * (n - 2) / 6;        // C(n,3)
                } else if (i == j && j != k) {
                    long n = c.get(i);
                    res += n * (n - 1) / 2 * c.getOrDefault(k, 0L); // C(n,2)*c[k]
                } else if (k > i && k > j) {
                    res += c.get(i) * c.get(j) * c.getOrDefault(k, 0L); // 三个不同
                }
            }
        return (int) (res % MOD);
    }
}
