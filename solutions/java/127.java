// 127. Word Ladder
import java.util.*;
class Solution {
    // 逐层 BFS 求最短转换序列长度：每层尝试所有单字母替换，
    // 命中 endWord 时返回路径长度；整层访问后从词表移除已见单词。
    public int ladderLength(String beginWord, String endWord, List<String> wordList) {
        Set<String> words = new HashSet<>(wordList);
        if (!words.contains(endWord)) return 0;

        Set<String> layer = new HashSet<>();
        layer.add(beginWord);
        int len = 1;
        while (!layer.isEmpty()) {
            len++;
            Set<String> newlayer = new HashSet<>();
            for (String w : layer) {
                char[] arr = w.toCharArray();
                for (int i = 0; i < arr.length; i++) {
                    char old = arr[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == old) continue;
                        arr[i] = c;
                        String nw = new String(arr);
                        if (nw.equals(endWord)) return len;
                        if (words.contains(nw)) newlayer.add(nw);
                    }
                    arr[i] = old;
                }
            }
            // 移除已访问的单词
            words.removeAll(newlayer);
            layer = newlayer;
        }
        return 0;
    }
}
