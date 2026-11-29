// 126. Word Ladder II
import java.util.*;

class Solution {
    // 逐层 BFS 扩展路径：layer 记录每个单词对应的所有到达路径，
    // 整层访问完后把该层单词从词表移除，保证只产生最短路径。
    public List<List<String>> findLadders(String beginWord, String endWord, List<String> wordList) {
        Set<String> words = new HashSet<>(wordList);
        List<List<String>> res = new ArrayList<>();
        if (!words.contains(endWord)) return res;

        Map<String, List<List<String>>> layer = new HashMap<>();
        List<List<String>> start = new ArrayList<>();
        List<String> sp = new ArrayList<>();
        sp.add(beginWord);
        start.add(sp);
        layer.put(beginWord, start);

        while (!layer.isEmpty()) {
            Map<String, List<List<String>>> newlayer = new HashMap<>();
            for (Map.Entry<String, List<List<String>>> e : layer.entrySet()) {
                String w = e.getKey();
                List<List<String>> paths = e.getValue();
                if (w.equals(endWord)) {
                    res.addAll(paths);
                    continue;
                }
                char[] arr = w.toCharArray();
                for (int i = 0; i < arr.length; i++) {
                    char old = arr[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == old) continue;
                        arr[i] = c;
                        String nw = new String(arr);
                        if (words.contains(nw)) {
                            for (List<String> p : paths) {
                                List<String> np = new ArrayList<>(p);
                                np.add(nw);
                                newlayer.computeIfAbsent(nw, k -> new ArrayList<>()).add(np);
                            }
                        }
                    }
                    arr[i] = old;
                }
            }
            // 移除已访问的单词
            for (String w : newlayer.keySet()) words.remove(w);
            layer = newlayer;
        }
        return res;
    }
}
