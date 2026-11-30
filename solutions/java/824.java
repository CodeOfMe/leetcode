// 824. Goat Latin
import java.util.*;
class Solution {
    private static boolean isVowel(char c) {
        c = Character.toLowerCase(c);
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    }

    // 按空格分词：元音开头保留原词，辅音开头把首字母移到末尾；再加 "ma" 再加 (i+2) 个 'a'，空格连接。
    public String toGoatLatin(String S) {
        String[] words = S.split(" ");
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < words.length; i++) {
            if (i > 0) out.append(' ');
            String w = words[i];
            if (isVowel(w.charAt(0))) {
                out.append(w);
            } else {
                out.append(w.substring(1)).append(w.charAt(0));
            }
            out.append("ma");
            for (int k = 0; k < i + 2; k++) out.append('a');
        }
        return out.toString();
    }
}
