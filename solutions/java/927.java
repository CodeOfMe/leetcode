// 927. Three Equal Parts
import java.util.*;
class Solution {
    public int[] threeEqualParts(int[] A) {
        int n = A.length;
        int sm = 0;
        for (int x : A) sm += x;
        if (sm % 3 != 0) return new int[]{-1, -1};
        int t = sm / 3;
        if (t == 0) return new int[]{0, n - 1};

        // breaks: 先放 0 占位，再依次记录 1 的下标
        ArrayList<Integer> breaks = new ArrayList<>();
        breaks.add(0);
        for (int i = 0; i < n; i++) if (A[i] == 1) breaks.add(i);

        int i1 = breaks.get(1), j1 = breaks.get(t), i2 = breaks.get(t + 1),
            j2 = breaks.get(2 * t), i3 = breaks.get(2 * t + 1), j3 = breaks.get(3 * t);

        // 三段长度必须一致（对应 Python 切片比较）
        if (j1 - i1 != j2 - i2 || j2 - i2 != j3 - i3) return new int[]{-1, -1};
        // 三段 [i1,j1] [i2,j2] [i3,j3] 必须完全相等
        int len = j1 - i1;
        for (int d = 0; d <= len; d++)
            if (!(A[i1 + d] == A[i2 + d] && A[i2 + d] == A[i3 + d]))
                return new int[]{-1, -1};

        if (i2 - j1 < n - j3 || i3 - j2 < n - j3) return new int[]{-1, -1};
        return new int[]{j1 + n - j3 - 1, j2 + n - j3};
    }
}
