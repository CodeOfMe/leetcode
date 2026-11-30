// 406. Queue Reconstruction by Height
import java.util.*;

class Solution {
    // 重建队列：按身高降序、k 升序排序后，逐个把人放到第 (k+1) 个空位（或与本人同高）
    public int[][] reconstructQueue(int[][] people) {
        int n = people.length;
        // 用 {0,0} 表示空位（身高为正整数），与 Python 里的 0 占位一致
        int[][] arr = new int[n][2];

        // 首先按高度降序排序，如果高度相同则按 k 升序排序
        Arrays.sort(people, (a, b) -> a[0] != b[0] ? b[0] - a[0] : a[1] - b[1]);

        for (int[] p : people) {
            int h = p[0], k = p[1];
            int cnt = 0;
            // 找到合适的位置插入当前人
            for (int i = 0; i < n; i++) {
                if (arr[i][0] == 0 || arr[i][0] == h) {
                    cnt++;
                    if (cnt == k + 1) {
                        arr[i][0] = h;
                        arr[i][1] = k;
                    }
                }
            }
        }
        return arr;
    }
}
