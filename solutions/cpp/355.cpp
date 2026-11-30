// 355. Twitter
#include "common.h"

class Twitter {
public:
    // 全局递减序号 + 所有推文；越小越新，忠实还原 Python 的排序思路
    vector<pair<int, pair<int, int>>> tweets;  // (order, (userId, tweetId))
    unordered_map<int, unordered_set<int>> following;
    int order;

    Twitter() {
        order = 0;
    }

    // 发布一条新推文
    void postTweet(int userId, int tweetId) {
        tweets.push_back({order, {userId, tweetId}});
        order -= 1;
    }

    // 获取用户最新十条推文
    vector<int> getNewsFeed(int userId) {
        vector<pair<int, pair<int, int>>> pool;
        for (auto& t : tweets) {
            int u = t.second.first;
            if (u == userId || following[userId].count(u)) {
                pool.push_back(t);
            }
        }
        sort(pool.begin(), pool.end());
        vector<int> res;
        for (int i = 0; i < (int)pool.size() && i < 10; i++) {
            res.push_back(pool[i].second.second);
        }
        return res;
    }

    // 关注一个博主
    void follow(int followerId, int followeeId) {
        following[followerId].insert(followeeId);
    }

    // 取消关注
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};
