// 726. Number of Atoms
import java.util.*;
class Solution {
    public String countOfAtoms(String formula) {
        // 使用 TreeMap 存储元素及其个数（自动按字母顺序排序），系数初始为 1
        Map<String, Integer> dic = new HashMap<>();
        int coeff = 1;
        Deque<Integer> stack = new ArrayDeque<>();
        StringBuilder elem = new StringBuilder();
        int cnt = 0, i = 0;

        // 反向遍历公式字符串
        for (int idx = formula.length() - 1; idx >= 0; idx--) {
            char c = formula.charAt(idx);
            if (Character.isDigit(c)) {
                // 如果是数字，则计算当前数字并加到计数中
                cnt += (c - '0') * (int) Math.pow(10, i);
                i += 1;
            } else if (c == ')') {
                // 如果是右括号，将系数压入栈，并更新当前系数
                stack.push(cnt);
                coeff *= cnt;
                i = cnt = 0;
            } else if (c == '(') {
                // 如果是左括号，弹出栈顶元素作为当前系数的除数
                coeff /= stack.pop();
                i = cnt = 0;
            } else if (Character.isUpperCase(c)) {
                // 如果是大写字母，则开始新元素名，并把之前累积的个数（反向）存到字典中
                elem.append(c);
                String name = elem.reverse().toString();
                elem.setLength(0);
                dic.put(name, dic.getOrDefault(name, 0) + (cnt == 0 ? 1 : cnt) * coeff);
                i = cnt = 0;
            } else { // 小写字母
                // 继续构建当前元素名称
                elem.append(c);
            }
        }

        // 将字典中的元素及其个数按照字母顺序输出
        TreeMap<String, Integer> sorted = new TreeMap<>(dic);
        StringBuilder res = new StringBuilder();
        for (Map.Entry<String, Integer> e : sorted.entrySet()) {
            res.append(e.getKey());
            if (e.getValue() > 1) res.append(e.getValue());
        }
        return res.toString();
    }
}
