// 870. Advantage Shuffle
impl Solution {
    // 贪心：A 降序视作栈（末尾最小），B 升序逐个尝试用 A 的更大者压制
    pub fn advantage_count(a: Vec<i32>, b: Vec<i32>) -> Vec<i32> {
        let mut a = a;
        a.sort_by(|x, y| y.cmp(x)); // A 降序，末尾是最小

        let mut non: Vec<i32> = Vec::new();        // 未分配（废牌）
        let mut res: Vec<i32> = vec![-1i32; a.len()]; // 结果哨兵 -1

        // B 按 (值, 原下标) 升序处理
        let mut pb: Vec<(i32, usize)> =
            b.iter().cloned().enumerate().map(|(i, v)| (v, i)).collect();
        pb.sort_by_key(|&(v, _)| v);

        for &(bv, oi) in &pb {
            // 把 A 末尾（最小）仍 <= bv 的移到废牌
            while let Some(&last) = a.last() {
                if last <= bv {
                    non.push(a.pop().unwrap());
                } else {
                    break;
                }
            }
            if !a.is_empty() {
                res[oi] = a.pop().unwrap(); // 用剩余最小值压制
            } else {
                break; // A 用尽
            }
        }
        // 把废牌填入尚未赋值的位置
        for slot in res.iter_mut() {
            if *slot == -1 {
                *slot = non.pop().unwrap();
            }
        }
        res
    }
}
