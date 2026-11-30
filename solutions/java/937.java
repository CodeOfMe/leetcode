// 937. Reorder Log Files
import java.util.*;
class Solution {
    public String[] reorderLogFiles(String[] logs) {
        List<String> letter = new ArrayList<>(), digit = new ArrayList<>();
        for (String l : logs) {
            int sp = l.indexOf(' ');
            char c = l.charAt(sp + 1);
            if (Character.isLetter(c)) letter.add(l);
            else digit.add(l);
        }
        // 按 (空格后的内容, 标识符) 排序，对应 Python 的 key=(x[sp:], x[:sp])
        letter.sort((x, y) -> {
            int sx = x.indexOf(' '), sy = y.indexOf(' ');
            String kx = x.substring(sx), ky = y.substring(sy);
            int c = kx.compareTo(ky);
            if (c != 0) return c;
            return x.substring(0, sx).compareTo(y.substring(0, sy));
        });
        letter.addAll(digit);
        return letter.toArray(new String[0]);
    }
}
