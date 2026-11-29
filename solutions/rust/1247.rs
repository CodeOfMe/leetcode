// 1247. Minimum Swaps to Make Strings Equal
impl Solution {
    // 统计错位对 xy 与 yx；同向两两配对各 1 次，剩余异向一对需 2 次
    pub fn minimum_swap(s1: String, s2: String) -> i32 {
        let mut xy = 0;
        let mut yx = 0;
        for (a, b) in s1.bytes().zip(s2.bytes()) {
            if a == b'x' && b == b'y' {
                xy += 1;
            } else if a == b'y' && b == b'x' {
                yx += 1;
            }
        }
        if xy % 2 != yx % 2 {
            return -1;
        }
        (xy + yx) / 2 + (xy % 2) * 2
    }
}
