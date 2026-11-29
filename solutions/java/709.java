// 709. To Lower Case
import java.util.*;
class Solution {
    // 把大写字母转成小写，其它字符不变
    public String toLowerCase(String s) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= 65 && c <= 90) sb.append((char) (c + 32));
            else sb.append(c);
        }
        return sb.toString();
    }
}
