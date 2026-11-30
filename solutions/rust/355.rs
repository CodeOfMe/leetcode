// 355. Twitter
use std::collections::{HashMap, HashSet};

// 全局递减序号 + 所有推文；越小越新，忠实还原 Python 的排序思路
pub struct Twitter {
    order: i32,
    // (order, userId, tweetId)
    tweets: Vec<(i32, i32, i32)>,
    following: HashMap<i32, HashSet<i32>>,
}

impl Twitter {
    fn new() -> Self {
        Twitter {
            order: 0,
            tweets: Vec::new(),
            following: HashMap::new(),
        }
    }

    // 发布一条新推文
    fn post_tweet(&mut self, user_id: i32, tweet_id: i32) {
        self.tweets.push((self.order, user_id, tweet_id));
        self.order -= 1;
    }

    // 获取用户最新十条推文
    fn get_news_feed(&mut self, user_id: i32) -> Vec<i32> {
        let empty = HashSet::new();
        let follows = self.following.get(&user_id).unwrap_or(&empty);
        let mut pool: Vec<(i32, i32, i32)> = self
            .tweets
            .iter()
            .filter(|t| t.1 == user_id || follows.contains(&t.1))
            .cloned()
            .collect();
        // 按序号升序（最新在前），取前 10 条
        pool.sort_by_key(|t| t.0);
        pool.into_iter().take(10).map(|t| t.2).collect()
    }

    // 关注一个博主
    fn follow(&mut self, follower_id: i32, followee_id: i32) {
        self.following
            .entry(follower_id)
            .or_insert_with(HashSet::new)
            .insert(followee_id);
    }

    // 取消关注
    fn unfollow(&mut self, follower_id: i32, followee_id: i32) {
        if let Some(s) = self.following.get_mut(&follower_id) {
            s.remove(&followee_id);
        }
    }
}
