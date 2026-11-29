// 492. Construct the Rectangle
impl Solution {
    pub fn construct_rectangle(area: i32) -> Vec<i32> {
        // 从平方根出发减小宽 w，直到整除 area，此时 l = area / w 最接近。
        let s = (area as f64).sqrt() as i32;
        let (mut l, mut w) = (s, s);
        while l * w != area {
            if area % w == 0 {
                l = area / w;
            } else {
                w -= 1;
            }
        }
        vec![l, w]
    }
}
