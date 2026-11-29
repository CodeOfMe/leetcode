// 1074. Number of Submatrices That Sum to Target
use std::collections::HashMap;

impl Solution {
    pub fn num_submatrix_sum_target(mut matrix: Vec<Vec<i32>>, target: i32) -> i32 {
        let m = matrix.len();
        let n = matrix[0].len();

        // 对每一行进行前缀和优化
        for row in matrix.iter_mut() {
            for i in 1..n {
                row[i] += row[i - 1];
            }
        }

        let mut res = 0;
        // 遍历所有可能的子矩阵列范围
        for left in 0..n {
            for right in left..n {
                let mut c: HashMap<i32, i32> = HashMap::new(); // 哈希表记录前缀和出现的次数
                c.insert(0, 1);
                let mut cur = 0i32; // 当前子矩阵的累计和

                // 遍历所有行
                for row in matrix.iter() {
                    // 计算当前子矩形单行的和
                    cur += row[right] - if left > 0 { row[left - 1] } else { 0 };
                    // 利用哈希表快速查找是否存在满足条件的前缀和
                    if let Some(&v) = c.get(&(cur - target)) {
                        res += v;
                    }
                    *c.entry(cur).or_insert(0) += 1; // 更新哈希表
                }
            }
        }
        res
    }
}
