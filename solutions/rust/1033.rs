// 1033. Moving Stones Until Consecutive
impl Solution {
    pub fn num_moves_stones(a: i32, b: i32, c: i32) -> Vec<i32> {
        // 排序，保证 a <= b <= c
        let mut s = vec![a, b, c];
        s.sort_unstable();
        let (a, b, c) = (s[0], s[1], s[2]);

        let m1 = b - 1 - a; // a 与 b 之间的空位数
        let m2 = c - b - 1; // b 与 c 之间的空位数

        // 有一侧只差一个空位时，一步即可补齐，最小次数为 1
        if a + 2 == b || b + 2 == c {
            return vec![1, m1 + m2];
        }

        let n1 = if b - 1 > a { 1 } else { 0 }; // 左侧有空位则需要一次移动
        let n2 = if b + 1 < c { 1 } else { 0 }; // 右侧有空位则需要一次移动
        vec![n1 + n2, m1 + m2]
    }
}
