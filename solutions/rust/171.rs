// 171. Excel Sheet Column Number
impl Solution {
    // 将 Excel 列标题转换为对应数字：'A'->1, 'Z'->26, 'AA'->27 ...
    // 正向遍历 res = res*26 + (char-'A'+1)，等价于 Python 按权重累加。
    pub fn title_to_number(s: String) -> i32 {
        let mut res = 0;
        for c in s.chars() {
            res = res * 26 + (c as i32 - 'A' as i32 + 1);
        }
        res
    }
}
