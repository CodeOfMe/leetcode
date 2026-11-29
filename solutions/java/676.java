// 676. Implement Magic Dictionary
import java.util.*;
class MagicDictionary {
    // 每个单词每个位置替换成 '\0' 作 key 的一部分，记录该位置出现过的字符集合
    Map<String, Integer> var = new HashMap<>();

    public MagicDictionary() {}

    static String key(int i, String s) { return i + "#" + s; }

    public void buildDict(String[] dictionary) {
        for (String word : dictionary) {
            char[] w = word.toCharArray();
            for (int i = 0; i < w.length; i++) {
                char save = w[i];
                w[i] = 0;
                var.merge(key(i, new String(w)), 1 << (save - 'a'), (a, b) -> a | b);
                w[i] = save;
            }
        }
    }

    public boolean search(String word) {
        char[] w = word.toCharArray();
        for (int i = 0; i < w.length; i++) {
            char save = w[i];
            w[i] = 0;
            Integer m = var.get(key(i, new String(w)));
            if (m != null && (m & ~(1 << (save - 'a'))) != 0) return true;
            w[i] = save;
        }
        return false;
    }
}
