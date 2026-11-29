// 646. 有序数组的平方
impl Solution {
    // 按每对第二个值排序后贪心：前驱右值 < 当前左值即可延长链路
    pub fn find_longest_chain(mut pairs: Vec<Vec<i32>>) -> i32 {
        pairs.sort_by_key(|p| p[1]);
        let mut res = 1;
        let mut pre = pairs[0][1];
        for i in 1..pairs.len() {
            if pre < pairs[i][0] {
                pre = pairs[i][1];
                res += 1;
            }
        }
        res
    }
}
