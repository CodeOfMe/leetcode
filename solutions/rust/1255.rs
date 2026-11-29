// 1255. Maximum Score Words Formed by Letters
impl Solution {
    // 回溯 DFS：每个单词跳过或选取（剩余字母足够时）；字母耗尽或单词耗尽即停
    fn dfs(words: &Vec<String>, score: &Vec<i32>, avail: [i32; 26], i: usize) -> i32 {
        let any = avail.iter().any(|&c| c > 0);
        if !any || i >= words.len() {
            return 0;
        }
        let skip = Self::dfs(words, score, avail, i + 1);
        let mut take = 0;
        let mut need = avail;
        let mut formable = true;
        let mut sc = 0;
        for c in words[i].chars() {
            let k = (c as u8 - b'a') as usize;
            if need[k] == 0 {
                formable = false;
                break;
            }
            need[k] -= 1;
            sc += score[k];
        }
        if formable {
            take = sc + Self::dfs(words, score, need, i + 1);
        }
        skip.max(take)
    }

    pub fn max_score_words(words: Vec<String>, letters: String, score: Vec<i32>) -> i32 {
        let mut avail = [0i32; 26];
        for c in letters.chars() {
            avail[(c as u8 - b'a') as usize] += 1;
        }
        Self::dfs(&words, &score, avail, 0)
    }
}
