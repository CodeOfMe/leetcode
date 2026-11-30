// 883. Projection Area of 3D Shapes
impl Solution {
    pub fn projection_area(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut top = 0i32;
        let mut front = 0i32;
        let mut side = 0i32;
        // 顶视图：非零元素个数；前视图：每行最大值之和
        for i in 0..n {
            let mut rowmax = 0i32;
            for j in 0..n {
                if grid[i][j] != 0 {
                    top += 1;
                }
                rowmax = rowmax.max(grid[i][j]);
            }
            front += rowmax;
        }
        // 侧视图：每列最大值之和
        for j in 0..n {
            let mut colmax = 0i32;
            for i in 0..n {
                colmax = colmax.max(grid[i][j]);
            }
            side += colmax;
        }
        top + front + side
    }
}
