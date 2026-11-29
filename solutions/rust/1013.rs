// 1013. Partition Array Into Three Parts With Equal Sum
impl Solution {
    pub fn can_three_parts_equal_sum(a: Vec<i32>) -> bool {
        let total: i32 = a.iter().sum();
        // 对齐 Python 的 floor 整除 //
        let mut tar = total / 3;
        if total % 3 != 0 && total < 0 {
            tar -= 1;
        }
        let mut sm = 0;
        let mut cnt = 0;
        for &x in &a {
            sm += x;
            if sm == tar {
                sm = 0;
                cnt += 1;
            }
        }
        cnt == 3
    }
}
