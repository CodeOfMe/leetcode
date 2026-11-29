// 784. Letter Case Permutation
import java.util.*;
class Solution {
    // BFS：bfs 保存当前生成的所有大小写组合，逐字符扩展
    public List<String> letterCasePermutation(String S) {
        List<String> bfs = new ArrayList<>();
        bfs.add("");
        for (char c : S.toCharArray()) {
            List<String> next = new ArrayList<>();
            if (Character.isDigit(c)) {
                // 数字：直接追加到每个已有组合之后
                for (String s : bfs) next.add(s + c);
            } else {
                // 字母：生成小写与大写两种可能
                for (String s : bfs) next.add(s + Character.toLowerCase(c));
                for (String s : bfs) next.add(s + Character.toUpperCase(c));
            }
            bfs = next;
        }
        return bfs;
    }
}
