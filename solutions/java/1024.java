// 1024. Video Stitching
import java.util.*;
class Solution {
    // 贪心（跳跃游戏 II）：按起始时间降序排序，起始相同按结束升序，
    // 从尾部弹出（top 当栈顶）即按起始时间递增取片段，每轮取能接上的最远结束。
    public int videoStitching(int[][] clips, int T) {
        Arrays.sort(clips, (a, b) -> {
            if (a[0] != b[0]) return Integer.compare(b[0], a[0]);
            return Integer.compare(a[1], b[1]);
        });

        int x = 0, cnt = 0, mx = 0;
        int top = clips.length;
        // 当还有片段且当前时间未达目标时继续扩展覆盖区间
        while (top > 0 && clips[top - 1][0] <= x && x < T) {
            while (top > 0 && clips[top - 1][0] <= x) {
                top--;
                mx = Math.max(mx, clips[top][1]);
            }
            if (mx > x) {
                // 更新当前位置为最远播放位置
                x = mx;
                cnt += 1;
            }
        }
        return x >= T ? cnt : -1;
    }
}
