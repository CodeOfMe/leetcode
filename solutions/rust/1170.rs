// 1170. Compare Strings by Frequency of the Smallest Character
impl Solution {
    // f(s) = 最小字符的出现次数
    fn freq(s: &str) -> i32 {
        let b = s.as_bytes();
        let minc = *b.iter().min().unwrap();
        b.iter().filter(|&&c| c == minc).count() as i32
    }
    pub fn num_smaller_by_frequency(queries: Vec<String>, words: Vec<String>) -> Vec<i32> {
        let mut f: Vec<i32> = words.iter().map(|w| Self::freq(w)).collect();
        f.sort();
        queries.iter().map(|q| {
            let v = Self::freq(q);
            // 对应 bisect(f, v)：第一个 > v 的位置
            let pos = f.partition_point(|&x| x <= v);
            (f.len() - pos) as i32
        }).collect()
    }
}
