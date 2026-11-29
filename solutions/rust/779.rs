// 779. K-th Symbol in Grammar
impl Solution {
    pub fn kth_grammar(n: i32, k: i32) -> i32 {
        // 求第 N 行第 K 列格子的值。
        // 若 N 大于 1，递归求上一层的值，再根据 K 的位置做异或；否则为 0。
        if n > 1 {
            Solution::kth_grammar(n - 1, (k + 1) / 2) ^ ((k - 1) % 2)
        } else {
            0
        }
    }
}
