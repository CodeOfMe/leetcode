// 355. Twitter
import java.util.*;

class Twitter {
    // 全局递减序号 + 所有推文；越小越新，忠实还原 Python 的排序思路
    int order;
    List<int[]> tweets;                       // {order, userId, tweetId}
    Map<Integer, Set<Integer>> following;

    public Twitter() {
        order = 0;
        tweets = new ArrayList<>();
        following = new HashMap<>();
    }

    // 发布一条新推文
    public void postTweet(int userId, int tweetId) {
        tweets.add(new int[]{order, userId, tweetId});
        order -= 1;
    }

    // 获取用户最新十条推文
    public List<Integer> getNewsFeed(int userId) {
        List<int[]> pool = new ArrayList<>();
        for (int[] t : tweets) {
            int u = t[1];
            if (u == userId || following.getOrDefault(userId, Collections.emptySet()).contains(u)) {
                pool.add(t);
            }
        }
        pool.sort((a, b) -> Integer.compare(a[0], b[0]));
        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < pool.size() && i < 10; i++) {
            res.add(pool.get(i)[2]);
        }
        return res;
    }

    // 关注一个博主
    public void follow(int followerId, int followeeId) {
        following.computeIfAbsent(followerId, k -> new HashSet<>()).add(followeeId);
    }

    // 取消关注
    public void unfollow(int followerId, int followeeId) {
        if (following.containsKey(followerId)) {
            following.get(followerId).remove(followeeId);
        }
    }
}
