// 388. Longest Absolute File Path
import java.util.*;
class Solution {
    // 按行处理，depth 为前导制表符数，pathlen[d] 记录深度 d 的路径长度
    public int lengthLongestPath(String input) {
        int maxlen = 0;
        Map<Integer, Integer> pathlen = new HashMap<>();
        pathlen.put(0, 0);
        for (String line : input.split("\n", -1)) {
            int depth = 0;
            while (depth < line.length() && line.charAt(depth) == '\t') depth++;
            String name = line.substring(depth); // 去掉前导制表符
            if (name.contains(".")) // 文件
                maxlen = Math.max(maxlen, pathlen.getOrDefault(depth, 0) + name.length());
            else // 目录，+1 为斜杠
                pathlen.put(depth + 1, pathlen.getOrDefault(depth, 0) + name.length() + 1);
        }
        return maxlen;
    }
}
