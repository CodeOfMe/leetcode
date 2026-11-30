// 459. Repeated Substring Pattern
class Solution {
    // 判断字符串能否由某个子串重复构成。
    // 遍历候选子串长度 i（从 2 到 len-1），若 len 能被 i 整除则检查 s 是否周期为 i。
    public boolean repeatedSubstringPattern(String s) {
        int len = s.length();
        if (len <= 1) return false;
        for (int i = 2; i < len; i++) {
            if (len % i != 0) continue;
            boolean ok = true;
            for (int j = i; j < len && ok; j++) {
                if (s.charAt(j) != s.charAt(j - i)) ok = false;
            }
            if (ok) return true;
        }
        return false;
    }
}
