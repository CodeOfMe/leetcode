// 1024. Video Stitching
#include "common.h"
class Solution {
public:
    // 贪心（跳跃游戏 II）：按起始时间降序排序，起始相同按结束升序，
    // 从尾部 pop 即按起始时间递增取片段，每轮取能接上的最远结束。
    int videoStitching(vector<vector<int>>& clips, int T) {
        sort(clips.begin(), clips.end(), [](const vector<int>& a, const vector<int>& b) {
            if (a[0] != b[0]) return a[0] > b[0];
            return a[1] < b[1];
        });

        int x = 0, cnt = 0, mx = 0;
        // 当还有片段且当前时间未达目标时继续扩展覆盖区间
        while (!clips.empty() && clips.back()[0] <= x && x < T) {
            while (!clips.empty() && clips.back()[0] <= x) {
                mx = max(mx, clips.back()[1]);
                clips.pop_back();
            }
            if (mx > x) {
                // 更新当前位置为最远播放位置
                x = mx;
                cnt += 1;
            }
        }
        return x >= T ? cnt : -1;
    }
};
