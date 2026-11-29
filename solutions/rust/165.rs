// 165. 比较版本号
// 按 '.' 分割逐段比较, 缺失段按 0 处理, 结果与原 Python 解等价。
impl Solution {
    pub fn compare_version(version1: String, version2: String) -> i32 {
        let a: Vec<i32> = version1
            .split('.')
            .map(|s| s.parse::<i32>().unwrap_or(0))
            .collect();
        let b: Vec<i32> = version2
            .split('.')
            .map(|s| s.parse::<i32>().unwrap_or(0))
            .collect();
        let len = a.len().max(b.len());
        for i in 0..len {
            let x = *a.get(i).unwrap_or(&0);
            let y = *b.get(i).unwrap_or(&0);
            if x > y {
                return 1;
            } else if x < y {
                return -1;
            }
        }
        0
    }
}
