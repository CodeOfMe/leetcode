// 1096. Brace Expansion II
import java.util.*;
class Solution {
    public List<String> braceExpansionII(String expression) {
        // 用栈同时存放结果集合与当前集合（List）以及栈标记，配合 cur 集合做笛卡尔拼接
        Deque<Object> stack = new ArrayDeque<>();
        List<String> res = new ArrayList<>();
        List<String> cur = new ArrayList<>();

        for (int i = 0; i < expression.length(); i++) {
            char v = expression.charAt(i);

            if (Character.isLetter(v)) {
                // 字母：拼接到每个已有子集；若 cur 为空则相当于从空串开始
                List<String> next = new ArrayList<>();
                if (cur.isEmpty()) {
                    next.add("" + v);
                } else {
                    for (String c : cur) next.add(c + v);
                }
                cur = next;
            } else if (v == '{') {
                // 左括号：把 res、cur 依次压栈，另起新集合
                stack.push(res);
                stack.push(cur);
                res = new ArrayList<>();
                cur = new ArrayList<>();
            } else if (v == '}') {
                // 右括号：弹出上一层 cur 与 res，做笛卡尔拼接
                @SuppressWarnings("unchecked")
                List<String> pre = (List<String>) stack.pop();
                @SuppressWarnings("unchecked")
                List<String> preRes = (List<String>) stack.pop();
                List<String> combined = new ArrayList<>(res);
                combined.addAll(cur);
                List<String> next = new ArrayList<>();
                if (pre.isEmpty()) {
                    for (String c : combined) next.add("" + c);
                } else {
                    for (String c : combined)
                        for (String p : pre) next.add(p + c);
                }
                cur = next;
                res = preRes;
            } else if (v == ',') {
                // 逗号：把当前集合并入结果集并清空
                res.addAll(cur);
                cur = new ArrayList<>();
            }
        }

        // 去重并排序
        List<String> all = new ArrayList<>(res);
        all.addAll(cur);
        List<String> out = new ArrayList<>(new TreeSet<>(all));
        return out;
    }
}
