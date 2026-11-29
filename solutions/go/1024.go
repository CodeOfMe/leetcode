// 1024. Video Stitching
package sol

import "sort"

// videoStitching 贪心（跳跃游戏 II）：按起始时间降序排序，起始相同按结束升序，
// 从尾部弹出（top 当栈顶）即按起始时间递增取片段，每轮取能接上的最远结束。
func videoStitching(clips [][]int, T int) int {
    sort.Slice(clips, func(i, j int) bool {
        if clips[i][0] != clips[j][0] {
            return clips[i][0] > clips[j][0]
        }
        return clips[i][1] < clips[j][1]
    })

    x, cnt, mx := 0, 0, 0
    top := len(clips)
    // 当还有片段且当前时间未达目标时继续扩展覆盖区间
    for top > 0 && clips[top-1][0] <= x && x < T {
        for top > 0 && clips[top-1][0] <= x {
            top--
            if clips[top][1] > mx {
                mx = clips[top][1]
            }
        }
        if mx > x {
            // 更新当前位置为最远播放位置
            x = mx
            cnt++
        }
    }
    if x >= T {
        return cnt
    }
    return -1
}
