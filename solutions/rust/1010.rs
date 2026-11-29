// 1010. Pairs of Songs With Total Durations Divisible by 60
impl Solution {
    // 计数配对：mod[k] 记录余数 k 的出现次数，mod[60] 复用为答案（对应 Python mod[-1]）。
    pub fn num_pairs_divisible_by60(time: Vec<i32>) -> i32 {
        let mut mod_arr = [0i32; 61];
        for &t in &time {
            let r = (t % 60) as usize;
            let need = (60 - r as i32) % 60;
            mod_arr[60] += mod_arr[need as usize];
            mod_arr[r] += 1;
        }
        mod_arr[60]
    }
}
