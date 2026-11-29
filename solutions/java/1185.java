// 1185. Day of the Week
import java.util.*;
class Solution {
    // 用 Sakamoto 算法计算星期，对应 Python 的 date(...).strftime("%A")
    public String dayOfTheWeek(int day, int month, int year) {
        String[] names = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
        int[] t = {0, 3, 2, 5, 0, 3, 5, 6, 1, 4, 6, 4};
        int y = year;
        if (month < 3) y -= 1;
        int w = (y + y / 4 - y / 100 + y / 400 + t[month - 1] + day) % 7;
        return names[w];
    }
}
