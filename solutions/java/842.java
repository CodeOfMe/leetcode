// 842. Split Array into Fibonacci Sequence
import java.util.*;
class Solution {
    String S;
    long mx;
    int n;
    List<Integer> result;

    // getStarter: 枚举前两个数 s1=S[:i], s2=S[i:j]
    long[][] getStarter() {
        List<long[]> arr = new ArrayList<>();
        for (int i = 1; i <= n - 2; i++) {
            for (int j = i + 1; j <= n - 1; j++) {
                String s1 = S.substring(0, i), s2 = S.substring(i, j);
                if ((s1.charAt(0) == '0' && s1.length() > 1) || (s2.charAt(0) == '0' && s2.length() > 1))
                    continue;
                arr.add(new long[]{Long.parseLong(s1), Long.parseLong(s2), j});
            }
        }
        return arr.toArray(new long[0][]);
    }

    // dfs: arr 已确定，i 为下一待匹配位置
    boolean dfs(List<Long> arr, int i) {
        if (i == n) { // 整个串被完整匹配
            for (long x : arr) result.add((int) x);
            return true;
        }
        long sm = arr.get(arr.size() - 2) + arr.get(arr.size() - 1);
        int l = String.valueOf(sm).length();
        if (i + l > n) return false;
        long nw = Long.parseLong(S.substring(i, i + l));
        // 新数须等于前两数之和、且不超过 mx
        if (nw == sm && 0 <= sm && sm < mx) {
            arr.add(nw);
            if (dfs(arr, i + l)) return true;
            arr.remove(arr.size() - 1);
        }
        return false;
    }

    public List<Integer> splitIntoFibonacci(String S) {
        this.S = S;
        this.n = S.length();
        this.mx = (long) Integer.MAX_VALUE; // 2**31 - 1
        long[][] q = getStarter();
        for (long[] p : q) {
            result = new ArrayList<>();
            List<Long> arr = new ArrayList<>(Arrays.asList(p[0], p[1]));
            if (dfs(arr, (int) p[2])) return result;
        }
        return new ArrayList<>();
    }
}
