// 566. Reshape the Matrix
impl Solution {
    // 展平后按 r*c 重组；若元素总数不符则返回原矩阵
    pub fn matrix_reshape(nums: Vec<Vec<i32>>, r: i32, c: i32) -> Vec<Vec<i32>> {
        let m = nums.len();
        let n = nums[0].len();
        // 展平为一维
        let mut flat: Vec<i32> = Vec::with_capacity(m * n);
        for row in &nums {
            flat.extend(row.iter().copied());
        }
        // 元素总数不符，返回原矩阵
        if (r * c) as usize != m * n {
            return nums;
        }
        // 按要求分割重组为 r 行 c 列
        let mut out: Vec<Vec<i32>> = Vec::with_capacity(r as usize);
        for i in 0..(r as usize) {
            out.push(flat[c as usize * i..c as usize * (i + 1)].to_vec());
        }
        out
    }
}
