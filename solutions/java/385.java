// 385. Mini Parser
import java.util.*;
class Solution {
    // 栈式解析：数字累加，逗号加到栈顶，'[' 压新元素并挂父，']' 弹出收尾。
    public NestedInteger deserialize(String s) {
        Deque<NestedInteger> stack = new ArrayDeque<>();
        StringBuilder num = new StringBuilder();
        NestedInteger last = null;
        for (char c : s.toCharArray()) {
            if (Character.isDigit(c) || c == '-') {
                num.append(c);
            } else if (c == ',' && num.length() > 0) {
                stack.peekLast().add(new NestedInteger(Integer.parseInt(num.toString())));
                num.setLength(0);
            } else if (c == '[') {
                NestedInteger elem = new NestedInteger();
                if (!stack.isEmpty()) stack.peekLast().add(elem);
                stack.addLast(elem);
            } else if (c == ']') {
                if (num.length() > 0) {
                    stack.peekLast().add(new NestedInteger(Integer.parseInt(num.toString())));
                    num.setLength(0);
                }
                last = stack.pollLast();
            }
        }
        if (last != null) return last;
        return new NestedInteger(Integer.parseInt(num.toString()));
    }
}

// LeetCode 评测方提供的类型，单文件归档里自行最小实现。
class NestedInteger {
    private Integer val;
    private final List<NestedInteger> list;
    public NestedInteger() { this.val = null; this.list = new ArrayList<>(); }
    public NestedInteger(int value) { this.val = value; this.list = null; }
    public boolean isInteger() { return val != null; }
    public Integer getInteger() { return val; }
    public void add(NestedInteger ni) { if (list != null) list.add(ni); }
}
