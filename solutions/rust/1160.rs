// 1160. Find Words That Can Be Formed with Characters
impl Solution {
    pub fn count_characters(words: Vec<String>, chars: String) -> i32 {
        let mut cc = [0i32; 26];
        for b in chars.bytes() {
            cc[(b - b'a') as usize] += 1;
        }
        let mut total = 0;
        for w in &words {
            let mut wc = [0i32; 26];
            let mut len = 0;
            for b in w.bytes() {
                wc[(b - b'a') as usize] += 1;
                len += 1;
            }
            let mut ok = true;
            for k in 0..26 {
                if wc[k] > cc[k] {
                    ok = false;
                    break;
                }
            }
            if ok {
                total += len;
            }
        }
        total
    }
}
