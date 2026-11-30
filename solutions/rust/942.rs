// 942. DI String Match
impl Solution {
    pub fn di_string_match(s: String) -> Vec<i32> {
        let mut l = 0;
        let mut r = s.len() as i32;
        let mut arr = Vec::with_capacity(s.len() + 1);
        for c in s.chars() {
            if c == 'I' {
                arr.push(l);
                l += 1;
            } else {
                arr.push(r);
                r -= 1;
            }
        }
        arr.push(l);
        arr
    }
}
