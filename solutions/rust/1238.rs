// 1238. Circular Permutation in Binary Representation
impl Solution {
    pub fn circular_permutation(n: i32, start: i32) -> Vec<i32> {
        // 通过格雷码公式 i ^ (i >> 1) 再与 start 异或，得到从 start 开始的循环排列
        let size = 1 << n;
        (0..size).map(|i| start ^ i ^ (i >> 1)).collect()
    }
}
