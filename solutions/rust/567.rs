// 567. Permutation in String
impl Solution {
    // 滑动窗口：cnt 记录窗口与 s1 的字符频率差，全为 0 即 s1 是某窗口排列
    pub fn check_inclusion(s1: String, s2: String) -> bool {
        let b1 = s1.as_bytes();
        let b2 = s2.as_bytes();
        let (n1, n2) = (b1.len(), b2.len());
        if n1 > n2 {
            return false; // s1 比 s2 长，不可能
        }
        let mut cnt = [0i32; 26];
        let mut nonzero = 0i32; // 非零计数项个数
        // 预处理初始窗口 [0, n1)
        for i in 0..n1 {
            let a = (b1[i] - b'a') as usize;
            let b = (b2[i] - b'a') as usize;
            if cnt[a] == 0 {
                nonzero += 1;
            }
            cnt[a] += 1;
            if cnt[a] == 0 {
                nonzero -= 1;
            }
            if cnt[b] == 0 {
                nonzero += 1;
            }
            cnt[b] -= 1;
            if cnt[b] == 0 {
                nonzero -= 1;
            }
        }
        // 滑动窗口检查
        let mut i = 0;
        for j in n1..n2 {
            if nonzero == 0 {
                return true; // 频率一致，找到排列
            }
            let inp = (b2[j] - b'a') as usize;
            let outp = (b2[i] - b'a') as usize;
            if cnt[inp] == 0 {
                nonzero += 1;
            }
            cnt[inp] -= 1;
            if cnt[inp] == 0 {
                nonzero -= 1;
            }
            if cnt[outp] == 0 {
                nonzero += 1;
            }
            cnt[outp] += 1;
            if cnt[outp] == 0 {
                nonzero -= 1;
            }
            i += 1;
        }
        nonzero == 0 // 检查最后窗口
    }
}
