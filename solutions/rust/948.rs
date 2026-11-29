// 948. Bag of Tokens
impl Solution {
    pub fn bag_of_tokens_score(mut tokens: Vec<i32>, mut power: i32) -> i32 {
        tokens.sort_unstable();              // 升序排序
        let (mut l, mut r, mut score) = (0i32, tokens.len() as i32 - 1, 0i32);
        while l <= r {
            if power >= tokens[l as usize] { // 用最小令牌换分数
                power -= tokens[l as usize];
                l += 1;
                score += 1;
            } else if score > 0 && l != r {  // 用最大令牌换回得分
                power += tokens[r as usize];
                r -= 1;
                score -= 1;
            } else {
                break;
            }
        }
        score
    }
}
