// 1021. Remove Outermost Parentheses
class Solution {
    // 逐字符扫描，左右括号数相等得到一个原子，去掉其最外层括号
    public String removeOuterParentheses(String S) {
        int l = 0, r = 0;
        StringBuilder res = new StringBuilder();
        StringBuilder cur = new StringBuilder();
        for (char s : S.toCharArray()) {
            cur.append(s);
            if (s == '(') l += 1;
            else if (s == ')') r += 1;
            if (l == r) {
                // cur[1:-1]
                res.append(cur.substring(1, cur.length() - 1));
                cur.setLength(0);
            }
        }
        return res.toString();
    }
}
