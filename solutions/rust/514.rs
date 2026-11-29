// 514. Freedom Trail
use std::collections::HashMap;

impl Solution {
    // 旋转环与键的最小步骤问题。
    // index_dict[c] 记录字符 c 在环中的所有位置；dp[i] 记录到达环上位置 i 的最小步骤数。
    // 环上两位置 i,j 的距离取顺时针/逆时针的较小者。
    pub fn find_rotate_steps(ring: String, key: String) -> i32 {
        let n = ring.len();
        let rb = ring.as_bytes();
        let kb = key.as_bytes();

        let mut index_dict: HashMap<u8, Vec<usize>> = HashMap::new();
        for i in 0..n {
            index_dict.entry(rb[i]).or_default().push(i);
        }

        let mut dp = vec![0i32; n];
        // 初始化：key 首字符在环中所有位置，初始步数为最小旋转 +1（按下按钮）
        for &i in index_dict.get(&kb[0]).unwrap() {
            dp[i] = (i.min(n - i)) as i32 + 1;
        }

        // 遍历 key 的其余字符，更新 dp
        for k in 1..kb.len() {
            let c = kb[k];
            let pre = c; // 忠实还原 Python：pre = c，源位置集合与目标相同
            let positions = index_dict.get(&c).unwrap().clone();
            for &i in &positions {
                let mut best = i32::MAX;
                for &j in index_dict.get(&pre).unwrap() {
                    let dist = if i >= j {
                        (i - j).min(n + j - i)
                    } else {
                        (j - i).min(n + i - j)
                    };
                    best = best.min(dp[j] + dist as i32);
                }
                dp[i] = best + 1;
            }
        }

        // 结果：key 末字符对应位置的最小 dp
        let mut res = i32::MAX;
        for &i in index_dict.get(&kb[kb.len() - 1]).unwrap() {
            res = res.min(dp[i]);
        }
        res
    }
}
