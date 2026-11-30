// 457. Circular Array Loop
use std::collections::HashSet;

impl Solution {
    // 忠实还原 Python 的"三遍集合传播"思路。
    // loops[mode][i] 是下标集合，mode=0 正方向、mode=1 负方向。
    // 三遍后若某 i 属于 loops[mode][i] 且不是自环(i != (i+num)%n)，则存在环。
    pub fn circular_array_loop(nums: Vec<i32>) -> bool {
        let n = nums.len();
        let mut loops = vec![
            vec![HashSet::new(); n],
            vec![HashSet::new(); n],
        ];
        for _loop in 0..3 {
            for i in 0..n {
                let num = nums[i];
                let mode = if num > 0 { 0usize } else { 1usize };
                // 对齐 Python 非负取模
                let dest = (((i as i64 + num as i64) % n as i64 + n as i64) % n as i64) as usize;
                if _loop == 2 && loops[mode][i].contains(&i) && i != dest {
                    return true;
                }
                if loops[mode][i].is_empty() {
                    loops[mode][dest].insert(i);
                } else {
                    let snapshot: Vec<usize> = loops[mode][i].iter().cloned().collect();
                    for x in snapshot {
                        loops[mode][dest].insert(x);
                    }
                }
            }
        }
        false
    }
}
