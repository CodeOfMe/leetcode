// 68. Text Justification
import java.util.*;
class Solution {
    public List<String> fullJustify(String[] words, int maxWidth) {
        // 贪心凑行；非末行两端对齐，末行左对齐
        List<String> res = new ArrayList<>();
        int used = 0;
        List<String> line = new ArrayList<>();
        for (String w : words) {
            if (line.isEmpty() || w.length() + used + line.size() <= maxWidth) {
                used += w.length();
                line.add(w);
            } else {
                StringBuilder buf = new StringBuilder();
                if (line.size() == 1) {
                    buf.append(line.get(0));
                    for (int t = 0; t < maxWidth - used; t++) buf.append(' ');
                } else {
                    int br = (maxWidth - used) / (line.size() - 1);
                    int extra = (maxWidth - used) % (line.size() - 1);
                    buf.append(line.get(0));
                    for (int k = 1; k < line.size(); k++) {
                        int sp = br + (k - 1 < extra ? 1 : 0);
                        for (int t = 0; t < sp; t++) buf.append(' ');
                        buf.append(line.get(k));
                    }
                }
                res.add(buf.toString());
                used = w.length();
                line.clear();
                line.add(w);
            }
        }
        // 最后一行左对齐
        StringBuilder buf = new StringBuilder();
        for (int k = 0; k < line.size(); k++) {
            if (k > 0) buf.append(' ');
            buf.append(line.get(k));
        }
        while (buf.length() < maxWidth) buf.append(' ');
        res.add(buf.toString());
        return res;
    }
}
