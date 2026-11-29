// 953. Verifying an Alien Dictionary
import java.util.*;
class Solution {
    public boolean isAlienSorted(String[] words, String order) {
        int[] ind = new int[256];        // 字符 -> 外星字母表次序
        for (int i = 0; i < 26; i++) ind[order.charAt(i)] = i;
        for (int w = 0; w + 1 < words.length; w++) {
            String a = words[w], b = words[w + 1];
            int la = a.length(), lb = b.length();
            if (la > lb && a.substring(0, lb).equals(b)) return false; // 短词是长词前缀
            for (int k = 0; k < la && k < lb; k++) {
                int x = ind[a.charAt(k)], y = ind[b.charAt(k)];
                if (x < y) break;        // 找到正确顺序
                else if (x > y) return false;
            }
        }
        return true;
    }
}
