// 1024. Video Stitching
impl Solution {
    // 贪心（跳跃游戏 II）：按起始时间降序排序，起始相同按结束升序，
    // 从尾部弹出（top 当栈顶）即按起始时间递增取片段，每轮取能接上的最远结束。
    pub fn video_stitching(mut clips: Vec<Vec<i32>>, t: i32) -> i32 {
        clips.sort_by(|a, b| {
            if a[0] != b[0] {
                b[0].cmp(&a[0])
            } else {
                a[1].cmp(&b[1])
            }
        });

        let mut x = 0i32;
        let mut cnt = 0i32;
        let mut mx = 0i32;
        let mut top = clips.len();
        // 当还有片段且当前时间未达目标时继续扩展覆盖区间
        while top > 0 && clips[top - 1][0] <= x && x < t {
            while top > 0 && clips[top - 1][0] <= x {
                top -= 1;
                if clips[top][1] > mx {
                    mx = clips[top][1];
                }
            }
            if mx > x {
                // 更新当前位置为最远播放位置
                x = mx;
                cnt += 1;
            }
        }
        if x >= t {
            cnt
        } else {
            -1
        }
    }
}
