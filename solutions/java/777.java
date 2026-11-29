// 777. Swap Adjacent in LR String
import java.util.*;
class Solution {
    public boolean canTransform(String start, String end) {
        // 使用列表分别记录 L 和 R 在 start 与 end 中的位置
        List<Integer> sL = new ArrayList<>(), sR = new ArrayList<>();
        List<Integer> eL = new ArrayList<>(), eR = new ArrayList<>();
        StringBuilder newS = new StringBuilder(), newE = new StringBuilder();

        // 将不含 X 的字符分别收集，并记录 L 和 R 在 start 中的位置
        for (int i = 0; i < start.length(); i++) {
            char c = start.charAt(i);
            if (c != 'X') {
                newS.append(c);
                if (c == 'L') sL.add(i); else sR.add(i);
            }
        }
        // 记录 L 和 R 在 end 中的位置
        for (int i = 0; i < end.length(); i++) {
            char c = end.charAt(i);
            if (c != 'X') {
                newE.append(c);
                if (c == 'L') eL.add(i); else eR.add(i);
            }
        }

        // 检查去掉 X 后的字符序列是否一致，以及 L 和 R 的数量是否相等
        if (newS.toString().equals(newE.toString()) && sL.size() == eL.size() && sR.size() == eR.size()) {
            // L 只能向左移动，R 只能向右移动，验证位置合法性
            boolean ok = true;
            for (int i = 0; i < sR.size(); i++) if (sR.get(i) > eR.get(i)) ok = false;
            for (int i = 0; i < sL.size(); i++) if (sL.get(i) < eL.get(i)) ok = false;
            if (ok) return true;
        }
        return false;
    }
}
