// 682. Baseball Game
impl Solution {
    // 栈 arr 处理数字与 C/D/+ 操作，最后求和
    pub fn cal_points(ops: Vec<String>) -> i32 {
        let mut arr: Vec<i32> = Vec::new();
        for op in &ops {
            let b = op.as_bytes();
            let c0 = b[0];
            if c0.is_ascii_digit() {
                arr.push(op.parse().unwrap());
            } else if c0 == b'-' && b.len() > 1 {
                arr.push(op.parse().unwrap());
            } else if c0 == b'C' && !arr.is_empty() {
                arr.pop();
            } else if c0 == b'D' && !arr.is_empty() {
                let last = *arr.last().unwrap();
                arr.push(last * 2);
            } else if arr.len() >= 2 {
                let n = arr.len();
                arr.push(arr[n - 1] + arr[n - 2]);
            }
        }
        arr.iter().sum()
    }
}
