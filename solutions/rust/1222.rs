// 1222. Queens That Can Attack the King
use std::collections::HashSet;

impl Solution {
    // dfs：从 (r,c) 出发沿方向 (dr,dc) 前进，遇到的第一个皇后即为可攻击者
    fn dfs(dr: i32, dc: i32, mut r: i32, mut c: i32,
           q: &HashSet<i32>, res: &mut Vec<Vec<i32>>) {
        // 确保在棋盘范围内
        while (0..=7).contains(&r) && (0..=7).contains(&c) {
            if q.contains(&(r * 8 + c)) { // 检查当前位置是否是皇后的位置
                res.push(vec![r, c]); // 添加结果并结束搜索
                break;
            }
            r += dr; // 向指定方向移动一行
            c += dc; // 向指定方向移动一列
        }
    }

    pub fn queens_attack_the_king(queens: Vec<Vec<i32>>, king: Vec<i32>) -> Vec<Vec<i32>> {
        // 将所有皇后的坐标编码进集合 q 以 O(1) 时间复杂度查找
        let mut q: HashSet<i32> = HashSet::new();
        for v in &queens {
            q.insert(v[0] * 8 + v[1]);
        }

        let mut res: Vec<Vec<i32>> = Vec::new(); // 存储结果

        // 遍历 8 个可能的方向，从 king 的位置开始搜索
        let dirs = [(-1, -1), (-1, 0), (-1, 1), (0, 1), (1, 1), (1, 0), (1, -1), (0, -1)];
        for (dr, dc) in dirs.iter() {
            Self::dfs(*dr, *dc, king[0], king[1], &q, &mut res);
        }
        res
    }
}
