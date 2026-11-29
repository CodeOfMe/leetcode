// 591. Tag Value Validator
import java.util.*;

class Solution {
    static final String CDATA_BEGIN = "![CDATA[";
    static final String CDATA_END = "]]>";

    // 收集从索引 i 开始的标签内容；遇到 '>' 结束，返回 null 表示未遇到
    private String collectTag(String s, int i) {
        int j = i;
        for (; j < s.length(); j++) {
            if (s.charAt(j) == '>') break;
        }
        if (j == s.length()) return null;  // 未遇到 '>'
        return s.substring(i + 1, j);
    }

    // 判断 tag 是否有效：长度 1..9 且仅含大写字母
    private boolean validTag(String tag) {
        if (tag.length() < 1 || tag.length() > 9) return false;
        for (char c : tag.toCharArray()) {
            if (!(c >= 'A' && c <= 'Z')) return false;
        }
        return true;
    }

    public boolean isValid(String s) {
        // 检查输入格式
        if (s.isEmpty() || s.charAt(0) != '<') return false;

        String tag = collectTag(s, 0);
        // 必须以 <tag> 开头、</tag> 结尾，且外层标签合法
        if (tag == null
                || !s.startsWith("<" + tag + ">")
                || !s.endsWith("</" + tag + ">")
                || !validTag(tag)) return false;

        // 去除已验证的起始和结束标签（对齐 Python 的宽松切片：越界则为空串）
        int start = tag.length() + 2;
        int stop = s.length() - (tag.length() + 3);
        if (start < 0) start = 0;
        if (stop < 0) stop = 0;
        s = (start < stop) ? s.substring(start, stop) : "";

        int i = 0;
        Deque<String> stack = new ArrayDeque<>();
        while (i < s.length()) {
            if (s.charAt(i) == '<') {
                tag = collectTag(s, i);
                if (tag == null) return false;
                if (tag.startsWith(CDATA_BEGIN)) {
                    // 检查 CDATA 区段
                    while (i < s.length() && !s.startsWith(CDATA_END, i)) i++;
                    if (!s.startsWith(CDATA_END, i)) return false;
                    i += 2;
                } else if (tag.startsWith("/")) {
                    // 检查结束标签
                    tag = tag.substring(1);
                    if (!validTag(tag) || stack.isEmpty() || !stack.pop().equals(tag)) return false;
                } else {
                    // 添加新的开始标签
                    if (!validTag(tag)) return false;
                    stack.push(tag);
                }
            }
            i++;
        }
        // 栈为空表示所有标签都正确闭合
        return stack.isEmpty();
    }
}
