// 521. Longest Uncommon Subsequence I
class Solution {
    // 若两串相等则不存在非公共子序列，返回 -1；否则返回两串长度的较大者。
    public int findLUSlength(String a, String b) {
        if (a.equals(b)) return -1;
        return Math.max(a.length(), b.length());
    }
}
