// 843. Guess the Word
// Master 是 LeetCode 提供的交互接口，这里给出最小自洽定义以便单文件编译
pub trait Master {
    fn guess(&mut self, word: String) -> i32;
}

impl Solution {
    // 统计两个词相同位置相同字符的个数
    fn match_count(a: &str, b: &str) -> i32 {
        a.chars()
            .zip(b.chars())
            .filter(|(x, y)| x == y)
            .count() as i32
    }

    // 每次选“与其它候选词完全不匹配次数最少”的词去猜，再按返回匹配数过滤候选词
    pub fn find_secret_word(wordlist: Vec<String>, master: &mut dyn Master) -> i32 {
        let mut n = 0;
        let mut cand: Vec<String> = wordlist;
        while n < 6 {
            // 统计每个候选词与其它候选词完全不匹配的次数（对应 permutations 有序对）
            let mut cnt: Vec<i32> = vec![0; cand.len()];
            for a in 0..cand.len() {
                for b in 0..cand.len() {
                    if a != b && Self::match_count(&cand[a], &cand[b]) == 0 {
                        cnt[a] += 1;
                    }
                }
            }
            // 选不匹配次数最少的候选词作为猜测（取第一个最小，对应 Python min）
            let mut best = 0usize;
            for a in 1..cand.len() {
                if cnt[a] < cnt[best] {
                    best = a;
                }
            }
            let guess = cand[best].clone();
            n = master.guess(guess.clone());
            // 过滤：只保留与猜测词匹配数等于 n 的候选词
            cand = cand
                .into_iter()
                .filter(|w| Self::match_count(w, &guess) == n)
                .collect();
        }
        n
    }
}
