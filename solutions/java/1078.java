// 1078. Occurrences After Bigram
import java.util.*;
class Solution {
    // 查找给定文本中，紧随在特定单词对 (first, second) 之后的第三个单词
    public String[] findOcurrences(String text, String first, String second) {
        // 将输入文本按空格分割成列表形式
        String[] words = text.split(" ");

        // 找到满足 words[i-2]==first 且 words[i-1]==second 的第三词
        List<String> res = new ArrayList<>();
        for (int i = 2; i < words.length; i++)
            if (words[i - 1].equals(second) && words[i - 2].equals(first))
                res.add(words[i]);

        return res.toArray(new String[0]);
    }
}
