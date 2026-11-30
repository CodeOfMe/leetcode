// 139. Word Break
import java.util.*;

class Solution {
    // 判断给定字符串 s 是否能使用 wordDict 中的单词拼接而成
    public boolean wordBreak(String s, List<String> wordDict) {
        // 初始化右边界列表和单词集合
        List<Integer> rightmosts = new ArrayList<>();
        rightmosts.add(0);
        Set<String> words = new HashSet<>(wordDict);

        // 遍历字符串 s 的每一个可能的结束位置 i
        for (int i = 1; i <= s.length(); i++) {
            // 对于当前结束位置 i，检查之前所有右边界位置 last_index
            for (int lastIndex : rightmosts) {
                // 若子串 s[lastIndex:i] 在单词集合中，则更新右边界列表
                if (words.contains(s.substring(lastIndex, i))) {
                    rightmosts.add(i);
                    if (i == s.length()) return true; // 已到达字符串末尾
                    break;
                }
            }
        }
        // 未找到满足条件的分割方式
        return false;
    }
}
