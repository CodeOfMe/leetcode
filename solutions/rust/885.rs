// 885. Spiral Matrix III
impl Solution {
    pub fn spiral_matrix_iii(r: i32, c: i32, r0: i32, c0: i32) -> Vec<Vec<i32>> {
        // 方向：上、右、下、左
        let direct = [[-1i32, 0], [0, 1], [1, 0], [0, -1]];
        let mut res: Vec<Vec<i32>> = vec![vec![r0, c0]]; // 起点
        let n = (r * c) as usize;
        let mut cr = r0; // 当前游标
        let mut cc = c0;
        let mut l = 1i32;
        let mut ind = 1usize;
        while res.len() < n {
            for _ in 0..2 { // 每层两个方向
                for _ in 0..l {
                    cr += direct[ind][0];
                    cc += direct[ind][1];
                    if cr >= 0 && cr < r && cc >= 0 && cc < c {
                        res.push(vec![cr, cc]);
                    }
                }
                ind = (ind + 1) % 4; // 换方向
            }
            l += 1; // 步长增加
        }
        res
    }
}
