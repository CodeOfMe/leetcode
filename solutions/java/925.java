// 925. Long Pressed Name
import java.util.*;
class Solution {
    // 判断 typed 是否为 name 的长按变形
    public boolean isLongPressedName(String name, String typed) {
        char pre = 0;            // 前一个字符
        int i = 0;               // name 索引
        for (char c : typed.toCharArray()) {
            if (i < name.length() && c == name.charAt(i)) {
                pre = name.charAt(i); i++;  // 与 name 当前字符匹配，前进
            } else if (c != pre) {
                return false;               // 与长按的前一字符也不同
            }
        }
        return i == name.length();          // name 是否已全部匹配
    }
}
