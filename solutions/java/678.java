// 678. Valid Parenthesis String
import java.util.*;
class Solution {
    // 两个栈分别记录左括号与星号下标，最后用星号匹配剩余左括号
    public boolean checkValidString(String s) {
        Deque<Integer> left = new ArrayDeque<>(), star = new ArrayDeque<>();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '(') left.push(i);
            else if (c == '*') star.push(i);
            else if (!left.isEmpty()) left.pop();
            else if (!star.isEmpty()) star.pop();
            else return false;
        }
        // 星号需在左括号之后才能填补
        while (!left.isEmpty() && !star.isEmpty() && left.peek() < star.peek()) {
            left.pop(); star.pop();
        }
        return left.isEmpty();
    }
}
