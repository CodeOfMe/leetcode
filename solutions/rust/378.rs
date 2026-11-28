// 378. Kth Smallest Element in a Sorted Matrix
impl Solution {
    // 忠实还原 Python：展平成一维，排序后取第 k-1 个元素
    pub fn kth_smallest(matrix: Vec<Vec<i32>>, k: i32) -> i32 {
        let mut flat: Vec<i32> = matrix.concat();
        flat.sort_unstable();
        flat[(k - 1) as usize]
    }
}
