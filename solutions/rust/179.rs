// 179. Largest Number
impl Solution {
    // 转成字符串后按 "a+b" 与 "b+a" 的字典序排序（降序拼接），最后去前导零
    pub fn largest_number(nums: Vec<i32>) -> String {
        let mut s: Vec<String> = nums.iter().map(|x| x.to_string()).collect();
        s.sort_by(|a, b| format!("{}{}", b, a).cmp(&format!("{}{}", a, b)));
        let res: String = s.concat();
        // 去掉前导零（全零时保留一个 '0'）
        let mut p = 0;
        let bytes = res.as_bytes();
        while p + 1 < bytes.len() && bytes[p] == b'0' {
            p += 1;
        }
        res[p..].to_string()
    }
}
