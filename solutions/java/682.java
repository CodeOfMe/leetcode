// 682. Baseball Game
import java.util.*;
class Solution {
    // 栈 arr 处理数字与 C/D/+ 操作，最后求和
    public int calPoints(String[] ops) {
        List<Integer> arr = new ArrayList<>();
        for (String op : ops) {
            char c0 = op.charAt(0);
            int n = arr.size();
            if (Character.isDigit(c0)) arr.add(Integer.parseInt(op));
            else if (c0 == '-' && op.length() > 1) arr.add(Integer.parseInt(op));
            else if (c0 == 'C' && n > 0) arr.remove(n - 1);
            else if (c0 == 'D' && n > 0) arr.add(arr.get(n - 1) * 2);
            else if (n >= 2) arr.add(arr.get(n - 1) + arr.get(n - 2));
        }
        int total = 0;
        for (int v : arr) total += v;
        return total;
    }
}
