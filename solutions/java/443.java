// 443. String Compression
import java.util.*;
class Solution {
    // 忠实还原 Python：用 ArrayList<Character> 模拟列表的 remove / add(插入) / 追加。
    // 遇到不同字符时把 count 的各位数字插入到位置 i；遇到相同字符则移除当前字符并累加 count；
    // 末尾相同字符则移除后追加 count+1 的数字。最后写回 chars 并返回压缩后的长度。
    public int compress(char[] chars) {
        List<Character> buf = new ArrayList<>();
        for (char c : chars) buf.add(c);
        char curr = buf.get(0);
        int count = 1, i = 1;
        while (i < buf.size()) {
            if (buf.get(i) != curr) {
                curr = buf.get(i);
                if (count > 1) {
                    String d = Integer.toString(count);
                    for (int k = 0; k < d.length(); k++) buf.add(i + k, d.charAt(k)); // 在位置 i 插入数字
                    i += d.length(); // 跳过已添加的计数字符
                }
            } else {
                if (i == buf.size() - 1) {
                    buf.remove(i); // 移除最后一个相同字符
                    String d = Integer.toString(count + 1);
                    for (int k = 0; k < d.length(); k++) buf.add(d.charAt(k)); // 追加数字
                    break;
                }
                buf.remove(i); // 移除当前字符
                count++;
            }
            i++;
        }
        for (int k = 0; k < buf.size() && k < chars.length; k++) chars[k] = buf.get(k);
        return buf.size();
    }
}
