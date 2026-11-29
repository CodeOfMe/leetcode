// 838. Push Dominoes
import java.util.*;
class Solution {
    public String pushDominoes(String dominoes) {
        int n = dominoes.length();
        // l[i]: 到右侧最近 L 的距离（中间无 R）；r[i]: 到左侧最近 R 的距离
        int[] l = new int[n], r = new int[n];
        Arrays.fill(l, -1);
        Arrays.fill(r, -1);
        int preR = -1;
        for (int i = 0; i < n; i++) {
            char c = dominoes.charAt(i);
            if (c == '.' && preR != -1) r[i] = i - preR;
            else if (c == 'R') preR = i;
            else if (c == 'L') preR = -1;
        }
        int preL = -1;
        for (int i = n - 1; i >= 0; i--) {
            char c = dominoes.charAt(i);
            if (c == '.' && preL != -1) l[i] = preL - i;
            else if (c == 'L') preL = i;
            else if (c == 'R') preL = -1;
        }
        StringBuilder res = new StringBuilder();
        for (int i = 0; i < n; i++) {
            char c = dominoes.charAt(i);
            if (c == 'L' || c == 'R') res.append(c);
            else if (l[i] != -1 && r[i] != -1) {
                if (l[i] < r[i]) res.append('L');
                else if (r[i] < l[i]) res.append('R');
                else res.append('.');
            } else if (l[i] != -1) res.append('L');
            else if (r[i] != -1) res.append('R');
            else res.append('.');
        }
        return res.toString();
    }
}
