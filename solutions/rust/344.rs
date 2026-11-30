// 344. Reverse String
impl Solution {
    // 原地反转字符数组
    pub fn reverse_string(s: &mut Vec<char>) {
        let n = s.len();
        // 遍历前半部分，交换 i 与对称位置末尾元素
        for i in 0..n / 2 {
            s.swap(i, n - i - 1);
        }
    }
}
