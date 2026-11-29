// 1018. Binary Prefix Divisible By 5
import java.util.*;
class Solution {
    // 逐个前缀判断能否被 5 整除。每步只对 5 取模避免溢出。
    public List<Boolean> prefixesDivBy5(int[] A) {
        List<Boolean> res = new ArrayList<>();
        int num = 0;
        for (int a : A) {
            num = ((num << 1) + a) % 5;
            res.add(num % 5 == 0);
        }
        return res;
    }
}
