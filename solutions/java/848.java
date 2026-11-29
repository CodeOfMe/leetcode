// 848. Shifting Letters
import java.util.*;

class Solution {
    public String shiftingLetters(String s, int[] shifts) {
        // sm 为从当前位置起的累积偏移量
        long sm = 0;
        for (int x : shifts) sm += x % 26;
        sm %= 26;

        char[] res = s.toCharArray();
        for (int i = 0; i < s.length(); i++) {
            // Java 的 % 对负数结果可为负，这里归一化成非负（对齐 Python）
            long m = ((sm % 26) + 26) % 26;
            long move = (long) s.charAt(i) + m;
            if (move > 122) move -= 26;
            res[i] = (char) move;
            sm -= shifts[i];
        }
        return new String(res);
    }
}
