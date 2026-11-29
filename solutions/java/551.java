// 551. Student Attendance Record I
import java.util.*;
class Solution {
    // 包含 "LLL" 或 'A' 出现超过一次即不合格
    public boolean checkRecord(String s) {
        int aCount = 0, lRun = 0;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == 'A') {
                if (++aCount > 1) return false;
                lRun = 0;
            } else if (c == 'L') {
                if (++lRun >= 3) return false; // 等价于出现 "LLL"
            } else {
                lRun = 0;
            }
        }
        return true;
    }
}
