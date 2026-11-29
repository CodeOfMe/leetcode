// 120. Triangle
impl Solution {
    // 自顶向下逐层累加，每个位置取上一层左/右较小者，返回底行最小值
    pub fn minimum_total(mut triangle: Vec<Vec<i32>>) -> i32 {
        let mut prev: Option<Vec<i32>> = None; // 上一层（累加后副本）
        for tri in triangle.iter_mut() {
            if let Some(p) = &prev {
                for i in 0..tri.len() {
                    if i >= p.len() {
                        // 落在上一层右侧之外，只能从左上累加
                        tri[i] += p[i - 1];
                    } else if i == 0 {
                        // 首元素只能累加上一层首元素
                        tri[i] += p[0];
                    } else {
                        // 取上一层左、右较小者累加
                        tri[i] += p[i - 1].min(p[i]);
                    }
                }
            }
            prev = Some(tri.clone()); // 更新前一层
        }
        let last = triangle.pop().unwrap();
        *last.iter().min().unwrap()
    }
}
