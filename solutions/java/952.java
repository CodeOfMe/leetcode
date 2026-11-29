// 952. Largest Component Size by Common Factor
import java.util.*;
class Solution {
    int[] parent;
    int find(int i) { return parent[i] == i ? i : (parent[i] = find(parent[i])); }
    List<Integer> primeFactors(int x) {
        List<Integer> res = new ArrayList<>();
        if (x % 2 == 0) { res.add(2); while (x % 2 == 0) x /= 2; }
        for (int i = 3; (long) i * i <= x; i += 2)
            if (x % i == 0) { res.add(i); while (x % i == 0) x /= i; }
        if (x > 2) res.add(x);
        return res;
    }
    public int largestComponentSize(int[] A) {
        int n = A.length;
        parent = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        Map<Integer, Integer> dic = new HashMap<>(); // 质因数 -> 最近出现的索引
        for (int i = 0; i < n; i++) {
            for (int p : primeFactors(A[i])) {
                if (dic.containsKey(p)) parent[find(i)] = find(dic.get(p));
                dic.put(p, i);
            }
        }
        Map<Integer, Integer> cnt = new HashMap<>();
        int best = 0;
        for (int i = 0; i < n; i++) {
            int r = find(i);
            int c = cnt.getOrDefault(r, 0) + 1;
            cnt.put(r, c);
            best = Math.max(best, c);
        }
        return best;
    }
}
