// 767. Reorganize String
import java.util.*;
class Solution {
    // 忠实还原 Python 的 Counter.most_common 贪心：每次取剩余频次最高的字符，
    // 若与上一个相同或计数为 0，则退到次高；都不可用则返回空串。
    // most_common 按频次降序、同频次保持首次出现顺序（稳定）。
    public String reorganizeString(String S) {
        int[] cnt = new int[26];
        List<Integer> order = new ArrayList<>();
        for (char ch : S.toCharArray()) {
            int idx = ch - 'a';
            if (cnt[idx] == 0) order.add(idx);
            cnt[idx]++;
        }
        int distinct = order.size();

        StringBuilder res = new StringBuilder();
        int n = S.length();
        while (res.length() < n) {
            // most_common：按 cnt 降序的稳定排序
            List<Integer> mc = new ArrayList<>(order);
            mc.sort((a, b) -> Integer.compare(cnt[b], cnt[a]));
            int i = 0;
            int c = mc.get(0);
            while (i + 1 < distinct &&
                   ((res.length() > 0 && res.charAt(res.length() - 1) == (char)(c + 'a')) || cnt[c] == 0)) {
                i++;
                c = mc.get(i);
            }
            if (cnt[c] == 0 || (res.length() > 0 && res.charAt(res.length() - 1) == (char)(c + 'a'))) {
                return "";
            }
            res.append((char)(c + 'a'));
            cnt[c]--;
        }
        return res.toString();
    }
}
