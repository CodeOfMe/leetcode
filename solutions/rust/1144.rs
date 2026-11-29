// 1144. Make Array Zigzag By Movement
impl Solution {
    pub fn moves_to_make_zigzag(n: Vec<i32>) -> i32 {
        let len = n.len();
        let mut moves = vec![0i32; len]; // 每个元素变成 zigzag 所需移动次数
        for i in 0..len {
            let mut mn = i32::MAX; // 左右邻居的最小值
            let mut has = false;
            if i >= 1 {
                mn = mn.min(n[i - 1]);
                has = true;
            }
            if i + 1 < len {
                mn = mn.min(n[i + 1]);
                has = true;
            }
            // 无邻居则无需移动，避免 i32::MAX 参与减法溢出
            moves[i] = if has { (n[i] - mn + 1).max(0) } else { 0 };
        }
        let mut even = 0i32;
        let mut odd = 0i32; // 偶数位之和 / 奇数位之和
        for i in 0..len {
            if i % 2 == 0 {
                even += moves[i];
            } else {
                odd += moves[i];
            }
        }
        even.min(odd)
    }
}
