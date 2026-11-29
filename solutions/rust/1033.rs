// 1033. Moving Stones Until Consecutive
impl Solution {
    pub fn num_moves_stones(a: i32, b: i32, c: i32) -> Vec<i32> {
        // 将三个数排序，方便后续计算移动次数
        let mut v = vec![a, b, c];
        v.sort();
        let (a, b, c) = (v[0], v[1], v[2]);

        let m1 = b - 1 - a; // a、b 之间的空位数
        let m2 = c - b - 1; // b、c 之间的空位数

        if a + 2 == b || b + 2 == c {
            // 有一侧只差一步就能贴上，最少 1 步
            return vec![1, m1 + m2];
        }

        let n1 = (b - 1 > a) as i32; // 左侧需要移动的次数
        let n2 = (b + 1 < c) as i32; // 右侧需要移动的次数
        vec![n1 + n2, m1 + m2]
    }
}
