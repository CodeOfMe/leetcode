// 89. Gray Code
// 生成 n 位格雷码序列：镜像反射法，逐位把已有序列逆序后加上对应 2 的幂
impl Solution {
    pub fn gray_code(n: i32) -> Vec<i32> {
        let mut results: Vec<i32> = vec![0]; // 起点为 0

        for i in 0..n {
            // 对当前序列逆序，并加上当前位的 2 的幂后追加
            let add = 1i32 << i;
            let len = results.len();
            for j in (0..len).rev() {
                results.push(results[j] + add);
            }
        }

        results
    }
}
