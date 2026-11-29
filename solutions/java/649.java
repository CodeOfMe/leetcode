// 649. Dota2 Senate
import java.util.*;

class Solution {
    // 逐轮模拟：banR/banD 记录 R/D 阵营需禁掉对方的剩余次数
    public String predictPartyVictory(String senate) {
        int banR = 0, banD = 0;
        String cur = senate;
        while (true) {
            int rCnt = 0, dCnt = 0;
            StringBuilder nxt = new StringBuilder();
            for (char s : cur.toCharArray()) {
                if (s == 'R') {
                    rCnt += 1;
                    if (banR > 0) banR -= 1;
                    else { banD += 1; dCnt -= 1; nxt.append(s); }
                } else if (s == 'D') {
                    dCnt += 1;
                    if (banD > 0) banD -= 1;
                    else { banR += 1; rCnt -= 1; nxt.append(s); }
                }
            }
            if (dCnt < 0 && 0 < rCnt) return "Radiant";
            if (rCnt < 0 && 0 < dCnt) return "Dire";
            cur = nxt.toString();
        }
    }
}
