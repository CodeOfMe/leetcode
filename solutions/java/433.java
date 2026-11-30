// 433. Minimum Genetic Mutation
import java.util.*;

class Solution {
    // 广度优先逐层扩展：每层尝试替换单个字符，命中基因库后移除避免重复访问
    public int minMutation(String start, String end, String[] bank) {
        Set<String> genes = new HashSet<>(Arrays.asList(bank));
        List<String> bfs = new ArrayList<>();
        bfs.add(start);
        int cnt = 0;
        char[] choices = {'A', 'G', 'T', 'C'};
        while (!bfs.isEmpty()) {
            List<String> arr = new ArrayList<>();
            for (String g : bfs) {
                if (g.equals(end)) return cnt;
                char[] ch = g.toCharArray();
                for (int i = 0; i < ch.length; i++) {
                    char orig = ch[i];
                    for (char c : choices) {
                        if (c == orig) continue;
                        ch[i] = c;
                        String s = new String(ch);
                        if (genes.contains(s)) {
                            arr.add(s);
                            genes.remove(s);
                        }
                    }
                    ch[i] = orig;
                }
            }
            bfs = arr;
            cnt++;
        }
        return -1;
    }
}
