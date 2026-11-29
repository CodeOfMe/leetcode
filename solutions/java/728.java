// 728. Self Dividing Numbers
import java.util.*;
class Solution {
    public List<Integer> selfDividingNumbers(int left, int right) {
        // 在左闭右闭区间 [left, right] 内的所有自除数
        // 自除数是指可以被它包含的每一位数整除的数。
        List<Integer> res = new ArrayList<>();
        for (int num = left; num <= right; num++) {
            int x = num;
            boolean ok = true;
            while (x > 0) {
                int d = x % 10;
                if (d == 0 || num % d != 0) {
                    ok = false;
                    break;
                }
                x /= 10;
            }
            if (ok) res.add(num);
        }
        return res;
    }
}
