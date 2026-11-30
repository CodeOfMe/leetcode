// 420. 强密码检验器
import java.util.*;
class Solution {
    public int strongPasswordChecker(String s) {
        int n = s.length();
        // 计算缺失的类型数量
        int missingType = 3;
        boolean hasLower = false, hasUpper = false, hasDigit = false;
        for (int i = 0; i < n; i++) {
            char c = s.charAt(i);
            if (c >= 'a' && c <= 'z') hasLower = true;   // 小写字母
            if (c >= 'A' && c <= 'Z') hasUpper = true;   // 大写字母
            if (c >= '0' && c <= '9') hasDigit = true;   // 数字
        }
        if (hasLower) missingType -= 1;
        if (hasUpper) missingType -= 1;
        if (hasDigit) missingType -= 1;

        int change = 0;  // 需要改变的操作数
        int one = 0, two = 0;  // len%3==0, len%3==1 的重复序列数量
        int p = 2;
        while (p < n) {
            if (s.charAt(p) == s.charAt(p - 1) && s.charAt(p) == s.charAt(p - 2)) {
                int length = 2;
                while (p < n && s.charAt(p) == s.charAt(p - 1)) {
                    length += 1;
                    p += 1;
                }
                change += length / 3;
                if (length % 3 == 0) one += 1;
                else if (length % 3 == 1) two += 1;
            } else {
                p += 1;
            }
        }

        if (n < 6) {
            return Math.max(missingType, 6 - n);
        } else if (n <= 20) {
            return Math.max(missingType, change);
        } else {
            int del = n - 20;  // 计算删除的字符数量
            change -= Math.min(del, one);
            change -= Math.min(Math.max(del - one, 0), two * 2) / 2;
            change -= Math.max(del - one - 2 * two, 0) / 3;
            return del + Math.max(missingType, change);
        }
    }
}
