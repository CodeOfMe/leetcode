// 556. Next Greater Element III
impl Solution {
    // 用十进制各位数字做下一个排列：找到可交换位置后排序后缀，得到更大的数
    pub fn next_greater_element(n: i32) -> i32 {
        let mut arr: Vec<u8> = n.to_string().into_bytes(); // 将整数转换为字节序列
        let len = arr.len();
        // 从右向左遍历，找到第一个满足 arr[l] < arr[r] 的位置 l
        if len >= 2 {
            for l in (0..len - 1).rev() {
                let mut r = len - 1;
                while l < r && arr[r] <= arr[l] {
                    r -= 1; // 右边不大于左边的就左移 r
                }
                if l != r {
                    // 交换 l 与 r，并对 l 之后的部分升序排序
                    arr.swap(l, r);
                    arr[l + 1..].sort();
                    // 转回整数并检查 32 位溢出
                    let s = String::from_utf8(arr.clone()).unwrap();
                    match s.parse::<i64>() {
                        Ok(num) if num >= i32::MIN as i64 && num <= i32::MAX as i64 => return num as i32,
                        _ => return -1,
                    }
                }
            }
        }
        -1 // 没有更大的数
    }
}
