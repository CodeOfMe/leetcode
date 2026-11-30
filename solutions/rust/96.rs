// 96. Unique Binary Search Trees
impl Solution {
    // 计算 n 个节点的二叉搜索树的数量（卡特兰数）
    pub fn num_trees(n: i32) -> i32 {
        let n = n as usize;
        if n <= 1 {
            return 1;
        }

        let mut catalan = vec![0i32; n + 1];
        // 初始化卡特兰数的前两个值
        catalan[0] = 1;
        catalan[1] = 1;

        for i in 2..=n {
            for j in 0..i {
                // 计算第 i 个节点时的卡特兰数值
                catalan[i] += catalan[j] * catalan[i - j - 1];
            }
        }

        catalan[n]
    }
}
