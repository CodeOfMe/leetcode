// 466. Count The Repetitions
impl Solution {
    // start 记录 s2_idx 在某个 s1_round 出现时对应的 s2_round。
    // 当同一个 s2_idx 再次出现，说明找到了循环节，据此跳过完整周期。
    pub fn get_repetitions(s1: String, n1: i32, s2: String, n2: i32) -> i32 {
        let b1 = s1.as_bytes();
        let b2 = s2.as_bytes();
        let (l1, l2) = (b1.len(), b2.len());
        // s2_idx 取值范围 [0, L2)，用数组模拟 Python 的 dict；-1 表示未记录
        let mut start_s1 = vec![-1i64; l2];
        let mut start_s2 = vec![0i64; l2];
        let mut s1_round: i64 = 0;
        let mut s2_round: i64 = 0;
        let mut s2_idx: usize = 0;
        while s1_round < n1 as i64 {
            s1_round += 1;
            for k in 0..l1 {
                // 当前字符匹配则移动 s2_idx
                if b1[k] == b2[s2_idx] {
                    s2_idx += 1;
                    // 完整匹配一个 s2 字符串
                    if s2_idx == l2 {
                        s2_round += 1;
                        s2_idx = 0;
                    }
                }
            }
            // 之前已遇到过相同 s2_idx，找到循环节
            if start_s1[s2_idx] != -1 {
                let prev_s1_round = start_s1[s2_idx];
                let prev_s2_round = start_s2[s2_idx];
                let circle_s1_round = s1_round - prev_s1_round;
                let circle_s2_round = s2_round - prev_s2_round;
                // 计算完整周期数量并加上剩余部分
                let mut res = (n1 as i64 - prev_s1_round) / circle_s1_round * circle_s2_round;
                let left_s1_round = (n1 as i64 - prev_s1_round) % circle_s1_round + prev_s1_round;
                for key in 0..l2 {
                    if start_s1[key] == left_s1_round {
                        res += start_s2[key];
                        break;
                    }
                }
                return (res / n2 as i64) as i32;
            } else {
                // 记录当前状态，供后续循环检查使用
                start_s1[s2_idx] = s1_round;
                start_s2[s2_idx] = s2_round;
            }
        }
        // 没有找到完整周期，直接计算结果
        (s2_round / n2 as i64) as i32
    }
}
