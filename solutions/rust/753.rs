// 753. Cracking the Safe
impl Solution {
    pub fn crack_safe(n: i32, k: i32) -> String {
        // 贪心构造 de Bruijn 序列：s 初始为 n-1 个 '0'，D 为 '9876543210' 的最后 k 个字符。
        // 迭代 k^n 次，每次选 D 中第一个使新后缀 (s+d)[-n:] 尚未出现在 s 中的数字 d 追加。
        let n = n as usize;
        let k = k as usize;
        let mut total = 1usize;
        for _ in 0..n { total *= k; } // k^n
        let mut s: String = "0".repeat(n - 1);
        let d_all = "9876543210";
        let d_chars: Vec<char> = d_all.chars().skip(10 - k).collect(); // 最后 k 个字符

        for _ in 0..total {
            let mut chosen = '0';
            let tail: String = s.chars().skip(s.len() - (n - 1)).collect(); // s 的最后 n-1 个字符
            for &d in &d_chars {
                let cand = format!("{}{}", tail, d); // 候选后缀 (s+d)[-n:]
                if !s.contains(&cand) { chosen = d; break; }
            }
            s.push(chosen);
        }
        s
    }
}
