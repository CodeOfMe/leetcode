// 638. 大礼包
impl Solution {
    // 深度优先搜索：cur 为当前已花费，needs 为剩余需求
    fn dfs(price: &Vec<i32>, special: &Vec<Vec<i32>>, cur: i32, needs: &Vec<i32>) -> i32 {
        // 不使用任何优惠券的直接购买成本
        let mut val = cur;
        for i in 0..needs.len() {
            val += price[i] * needs[i];
        }
        // 遍历所有优惠券组合
        for s in special {
            // 检查每种商品数量都不小于优惠券中要求的数量
            if needs.iter().enumerate().all(|(i, &n)| n >= s[i]) {
                // 使用优惠券后的新需求
                let nxt: Vec<i32> = needs
                    .iter()
                    .enumerate()
                    .map(|(i, &n)| n - s[i])
                    .collect();
                let cand = Self::dfs(price, special, cur + s[s.len() - 1], &nxt);
                if cand < val {
                    val = cand;
                }
            }
        }
        val
    }

    // 从 0 元开始按初始需求计算最小花费
    pub fn shopping_offers(price: Vec<i32>, special: Vec<Vec<i32>>, needs: Vec<i32>) -> i32 {
        Self::dfs(&price, &special, 0, &needs)
    }
}
