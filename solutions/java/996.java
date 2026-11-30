// 996. Number of Squareful Arrays
import java.util.*;
class Solution {
    Map<Integer, Integer> cnt = new HashMap<>();
    Map<Integer, List<Integer>> nex = new HashMap<>();
    int res = 0;

    static boolean isSquare(int s) {
        int r = (int)(Math.sqrt(s) + 0.5);
        return r * r == s;
    }

    void dfs(int num) {
        if (cnt.isEmpty()) res += 1;
        for (int nw : nex.getOrDefault(num, Collections.emptyList())) {
            if (cnt.containsKey(nw)) {
                if (cnt.get(nw) - 1 == 0) cnt.remove(nw); else cnt.put(nw, cnt.get(nw) - 1);
                dfs(nw);
                cnt.put(nw, cnt.getOrDefault(nw, 0) + 1);
            }
        }
    }

    public int numSquarefulPerms(int[] A) {
        cnt.clear();
        nex.clear();
        res = 0;
        for (int a : A) cnt.put(a, cnt.getOrDefault(a, 0) + 1);
        Set<Integer> uniq = new TreeSet<>();
        for (int a : A) uniq.add(a);
        for (int a : uniq)
            for (int b : uniq)
                if (isSquare(a + b)) nex.computeIfAbsent(a, k -> new ArrayList<>()).add(b);
        for (int a : uniq) {
            if (cnt.get(a) - 1 == 0) cnt.remove(a); else cnt.put(a, cnt.get(a) - 1);
            dfs(a);
            cnt.put(a, cnt.getOrDefault(a, 0) + 1);
        }
        return res;
    }
}
