// 649. Dota2 参议院
impl Solution {
    // 逐轮模拟：ban_r/ban_d 记录 R/D 阵营需禁掉对方的剩余次数
    pub fn predict_party_victory(senate: String) -> String {
        let mut ban_r = 0i32;
        let mut ban_d = 0i32;
        let mut cur = senate;
        loop {
            let mut r_cnt = 0i32;
            let mut d_cnt = 0i32;
            let mut nxt = String::new();
            for s in cur.chars() {
                if s == 'R' {
                    r_cnt += 1;
                    if ban_r > 0 {
                        ban_r -= 1;
                    } else {
                        ban_d += 1;
                        d_cnt -= 1;
                        nxt.push(s);
                    }
                } else if s == 'D' {
                    d_cnt += 1;
                    if ban_d > 0 {
                        ban_d -= 1;
                    } else {
                        ban_r += 1;
                        r_cnt -= 1;
                        nxt.push(s);
                    }
                }
            }
            if d_cnt < 0 && 0 < r_cnt {
                return "Radiant".to_string();
            }
            if r_cnt < 0 && 0 < d_cnt {
                return "Dire".to_string();
            }
            cur = nxt;
        }
    }
}
