// 1089. Duplicate Zeros
impl Solution {
    // 直接在原数组上操作，不返回任何值。遍历数组并处理 0 元素的复制逻辑。
    // 忠实还原 Python：先复制原数组副本，再按副本写入 arr。
    pub fn duplicate_zeros(arr: &mut Vec<i32>) {
        let copy: Vec<i32> = arr.clone();
        let n = arr.len();
        let mut i = 0usize;
        for &num in copy.iter() {
            if i >= n {
                break;
            }
            arr[i] = num;
            if num == 0 {
                i += 1;
                if i < n {
                    arr[i] = num;
                }
            }
            i += 1;
        }
    }
}
