// 504. Base 7
import java.util.*;
class Solution {
    public String convertToBase7(int num) {
        // 前导：正数空、零为 "0"、负数加负号；随后取绝对值循环取模 7。
        String lead;
        if (num > 0) lead = "";
        else if (num == 0) lead = "0";
        else lead = "-";

        int n = Math.abs(num);
        List<Integer> res = new ArrayList<>();
        while (n != 0) {
            res.add(n % 7);
            n /= 7;
        }
        StringBuilder sb = new StringBuilder(lead);
        for (int i = res.size() - 1; i >= 0; i--) sb.append(res.get(i).intValue());
        return sb.toString();
    }
}
